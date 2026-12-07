// ElectroLab acceptance tests (Qt-independent, no external framework).
#include "circuit.hpp"

#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

using namespace electrolab;

namespace {

int g_checks = 0;
int g_failed = 0;

void report(bool ok, const char* expr, const char* file, int line) {
    ++g_checks;
    if (!ok) {
        ++g_failed;
        std::cerr << file << ":" << line << ": CHECK FAILED: " << expr << "\n";
    }
}

bool near(double a, double b, double rel = 1e-12) {
    return std::fabs(a - b) <= rel * std::fmax(std::fabs(a), std::fabs(b));
}

#define CHECK(expr) report(static_cast<bool>(expr), #expr, __FILE__, __LINE__)
#define CHECK_NEAR(a, b) report(near((a), (b)), #a " ~= " #b, __FILE__, __LINE__)
#define CHECK_THROWS(stmt)                                     \
    do {                                                       \
        bool thrown_ = false;                                  \
        try {                                                  \
            stmt;                                              \
        } catch (const CircuitError&) {                        \
            thrown_ = true;                                    \
        }                                                      \
        report(thrown_, "throws: " #stmt, __FILE__, __LINE__); \
    } while (0)

Circuit reference(Topology t) {
    Circuit c;
    c.setVoltage(12.0);
    c.setTopology(t);
    c.addResistor("R1", 100.0);
    c.addResistor("R2", 200.0);
    return c;
}

std::filesystem::path tempFile(const std::string& name) {
    return std::filesystem::temp_directory_path() / ("electrolab_test_" + name);
}

void writeRaw(const std::filesystem::path& p, const std::string& s) {
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    out << s;
}

void testSeriesReference() {
    const AnalysisResult r = reference(Topology::Series).analyze();
    CHECK_NEAR(r.equivalentResistance, 300.0);
    CHECK_NEAR(r.totalCurrent, 0.04);
    CHECK_NEAR(r.totalPower, 0.48);
    CHECK(r.items.size() == 2);
    CHECK_NEAR(r.items[0].voltage, 4.0);
    CHECK_NEAR(r.items[1].voltage, 8.0);
    CHECK_NEAR(r.items[0].current, 0.04);
    CHECK_NEAR(r.items[1].current, 0.04);
    CHECK_NEAR(r.items[0].power, 0.16);
    CHECK_NEAR(r.items[1].power, 0.32);
    CHECK(r.allLawsOk());
}

void testParallelReference() {
    const AnalysisResult r = reference(Topology::Parallel).analyze();
    CHECK_NEAR(r.equivalentResistance, 200.0 / 3.0);
    CHECK_NEAR(r.totalCurrent, 0.18);
    CHECK_NEAR(r.totalPower, 2.16);
    CHECK_NEAR(r.items[0].voltage, 12.0);
    CHECK_NEAR(r.items[1].voltage, 12.0);
    CHECK_NEAR(r.items[0].current, 0.12);
    CHECK_NEAR(r.items[1].current, 0.06);
    CHECK_NEAR(r.items[0].power, 1.44);
    CHECK_NEAR(r.items[1].power, 0.72);
    CHECK(r.allLawsOk());
}

void testConservation() {
    // Deterministic pseudo-random circuits with resistances spanning 15 decades.
    std::uint64_t state = 88172645463325252ull;
    auto rnd = [&state]() {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return static_cast<double>(state >> 11) / 9007199254740992.0;  // [0,1)
    };
    for (Topology t : {Topology::Series, Topology::Parallel}) {
        for (int trial = 0; trial < 20; ++trial) {
            Circuit c;
            c.setTopology(t);
            c.setVoltage(rnd() * 1.0e6);
            const int n = 1 + static_cast<int>(rnd() * 60.0);
            for (int i = 0; i < n; ++i) {
                const double ohms = 0.001 * std::pow(10.0, rnd() * 15.0);
                c.addResistor("X" + std::to_string(i), std::fmin(ohms, 1.0e12));
            }
            const AnalysisResult r = c.analyze();
            CHECK(r.voltageLawOk);
            CHECK(r.currentLawOk);
            CHECK(r.powerLawOk);
            if (t == Topology::Series)
                CHECK(near(r.sumVoltage, c.voltage(), 1e-9));
            else
                CHECK(near(r.sumCurrent, r.totalCurrent, 1e-9));
            CHECK(near(r.sumPower, r.totalPower, 1e-9));
        }
    }
    // Zero volts: everything is exactly zero and laws still hold.
    Circuit z = reference(Topology::Series);
    z.setVoltage(0.0);
    const AnalysisResult r = z.analyze();
    CHECK(r.totalCurrent == 0.0 && r.totalPower == 0.0 && r.allLawsOk());
}

void testValidationBounds() {
    Circuit c;
    c.setVoltage(0.0);
    c.setVoltage(1.0e6);
    CHECK_THROWS(c.setVoltage(-0.001));
    CHECK_THROWS(c.setVoltage(1.0e6 + 1.0));
    CHECK_THROWS(c.setVoltage(std::nan("")));
    CHECK_THROWS(c.setVoltage(HUGE_VAL));
    CHECK(c.voltage() == 1.0e6);

    c.addResistor("min", 0.001);
    c.addResistor("max", 1.0e12);
    CHECK_THROWS(c.addResistor("a", 0.0009));
    CHECK_THROWS(c.addResistor("b", 1.0e12 * 1.0001));
    CHECK_THROWS(c.addResistor("c", 0.0));
    CHECK_THROWS(c.addResistor("d", -5.0));
    CHECK_THROWS(c.addResistor("e", std::nan("")));
    CHECK_THROWS(c.addResistor("f", HUGE_VAL));
    CHECK(c.size() == 2);
}

void testErrorsKeepCircuit() {
    Circuit c = reference(Topology::Series);
    const Circuit snapshot = c;

    CHECK_THROWS(c.addResistor("R3", 0.0));             // out of range
    CHECK_THROWS(c.addResistor("R3", 2.0e12));          // out of range
    CHECK_THROWS(c.addResistor("R1", 50.0));            // duplicate
    CHECK_THROWS(c.addResistor("bad name", 50.0));      // space
    CHECK_THROWS(c.addResistor("tab\tname", 50.0));     // tab
    CHECK_THROWS(c.addResistor("new\nline", 50.0));     // newline
    CHECK_THROWS(c.addResistor("nb\xC2\xA0sp", 50.0));  // NBSP
    CHECK_THROWS(c.addResistor("", 50.0));              // empty
    CHECK_THROWS(c.addResistor(std::string(65, 'x'), 50.0));
    CHECK_THROWS(c.updateResistor(0, "R2", 10.0));  // rename to a duplicate
    CHECK_THROWS(c.updateResistor(0, "R1", 1.0e13));
    CHECK_THROWS(c.updateResistor(9, "R9", 10.0));
    CHECK_THROWS(c.removeResistor(9));
    CHECK_THROWS(c.setVoltage(-1.0));
    CHECK(c == snapshot);

    c.updateResistor(0, "R1", 150.0);  // same name on same index is fine
    CHECK(c.resistors()[0].ohms == 150.0);
    c.removeResistor(1);
    CHECK(c.size() == 1);

    Circuit empty;
    CHECK_THROWS(empty.analyze());
}

void testResistorLimit() {
    Circuit c;
    for (std::size_t i = 0; i < kMaxResistors; ++i) c.addResistor("R" + std::to_string(i), 1.0);
    CHECK(c.size() == 1000);
    CHECK_THROWS(c.addResistor("overflow", 1.0));
    CHECK(c.size() == 1000);
    CHECK(c.analyze().allLawsOk());
}

void testSaveLoadRoundTrip() {
    const auto path = tempFile("roundtrip.txt");
    Circuit c;
    c.setVoltage(0.1 + 0.2);  // non-representable decimal: must survive exactly
    c.setTopology(Topology::Parallel);
    c.addResistor("R_a", 1.0 / 3.0);
    c.addResistor("\xD9\x85\xD9\x82\xD8\xA7\xD9\x88\xD9\x85\xD8\xAA", 4700.5);  // Persian name
    c.save(path);

    Circuit loaded;
    loaded.load(path);
    CHECK(loaded == c);
    std::filesystem::remove(path);

    // Windows line endings are accepted.
    writeRaw(path, "ELECTROLAB_CIRCUIT 1\r\nVOLTAGE 5\r\nTOPOLOGY S\r\nCOUNT 1\r\nR A 10\r\nEND\r\n");
    Circuit crlf;
    crlf.load(path);
    CHECK(crlf.voltage() == 5.0 && crlf.size() == 1);
    std::filesystem::remove(path);

    Circuit empty;
    CHECK_THROWS(empty.save(path));
    CHECK(!std::filesystem::exists(path));
}

void testCorruptFilesKeepCircuit() {
    const auto path = tempFile("corrupt.txt");
    Circuit current = reference(Topology::Parallel);
    const Circuit snapshot = current;

    const std::string bad[] = {
        "",                                                                               // empty
        "garbage",                                                                        // wrong format
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 2\nR R1 100\n",              // truncated
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 2\nR R1 100\nR R2 200\n",    // no END
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 2\nR R1 100\nEND\n",         // count mismatch
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 1\nR R1 100\nR R2 5\nEND\n", // extra resistor
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 1\nR R1 100\nEND\nextra\n",  // trailing data
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY X\nCOUNT 1\nR R1 100\nEND\n",         // bad topology
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE -3\nTOPOLOGY S\nCOUNT 1\nR R1 100\nEND\n",         // voltage range
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE abc\nTOPOLOGY S\nCOUNT 1\nR R1 100\nEND\n",        // voltage text
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 1\nR R1 0.0001\nEND\n",      // R too small
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 1\nR R1 1e13\nEND\n",        // R too large
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 1\nR R1 12abc\nEND\n",       // R garbage
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 2\nR R1 1\nR R1 2\nEND\n",   // duplicate names
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 1\nR R 1 2 3\nEND\n",        // space in name
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 0\nEND\n",                   // zero resistors
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 1001\nEND\n",                // too many
        "ELECTROLAB_CIRCUIT 1\nVOLTAGE 12\nTOPOLOGY S\nCOUNT -1\nEND\n",                  // negative count
        "ELECTROLAB_CIRCUIT 2\nVOLTAGE 12\nTOPOLOGY S\nCOUNT 1\nR R1 1\nEND\n",           // wrong version
    };
    for (const std::string& content : bad) {
        writeRaw(path, content);
        CHECK_THROWS(current.load(path));
        CHECK(current == snapshot);
    }
    std::filesystem::remove(path);

    CHECK_THROWS(current.load(tempFile("does_not_exist.txt")));
    CHECK(current == snapshot);
}

}  // namespace

int main() {
    try {
        testSeriesReference();
        testParallelReference();
        testConservation();
        testValidationBounds();
        testErrorsKeepCircuit();
        testResistorLimit();
        testSaveLoadRoundTrip();
        testCorruptFilesKeepCircuit();
    } catch (const std::exception& e) {
        std::cerr << "Unexpected exception: " << e.what() << "\n";
        return 2;
    }
    std::cout << g_checks - g_failed << "/" << g_checks << " checks passed\n";
    return g_failed == 0 ? 0 : 1;
}
