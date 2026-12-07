// ElectroLab core: DC resistive circuit model, validation, analysis, save/load.
// Pure C++17, no Qt dependency. Header-only.
#ifndef ELECTROLAB_CIRCUIT_HPP
#define ELECTROLAB_CIRCUIT_HPP

#include <cctype>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace electrolab {

inline constexpr double kMinVoltage = 0.0;
inline constexpr double kMaxVoltage = 1.0e6;
inline constexpr double kMinResistance = 0.001;
inline constexpr double kMaxResistance = 1.0e12;
inline constexpr std::size_t kMinResistors = 1;
inline constexpr std::size_t kMaxResistors = 1000;
inline constexpr std::size_t kMaxNameLength = 64;
inline constexpr std::size_t kMaxFileBytes = 4u * 1024u * 1024u;
inline constexpr double kConservationTolerance = 1.0e-9;

/// Every validation / parsing / I-O failure is reported with this type.
class CircuitError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

enum class Topology : char { Series = 'S', Parallel = 'P' };

inline char topologyToChar(Topology t) { return static_cast<char>(t); }

inline Topology topologyFromChar(char c) {
    if (c == 'S') return Topology::Series;
    if (c == 'P') return Topology::Parallel;
    throw CircuitError(std::string("Invalid topology '") + c + "': expected 'S' (series) or 'P' (parallel).");
}

inline const char* topologyName(Topology t) {
    return t == Topology::Series ? "Series" : "Parallel";
}

namespace detail {

inline std::string formatNumber(double v) {
    std::ostringstream os;
    os.imbue(std::locale::classic());
    os << std::setprecision(17) << v;
    return os.str();
}

inline bool nearlyEqual(double a, double b, double tol) {
    const double scale = std::fmax(std::fabs(a), std::fabs(b));
    return std::fabs(a - b) <= tol * scale;
}

inline bool hasUnicodeSpace(const std::string& s) {
    auto at = [&s](std::size_t k) -> unsigned { return k < s.size() ? static_cast<unsigned char>(s[k]) : 0u; };
    for (std::size_t i = 0; i < s.size(); ++i) {
        const unsigned b0 = at(i);
        if (b0 == 0xC2 && (at(i + 1) == 0xA0 || at(i + 1) == 0x85)) return true;  // NBSP, NEL
        if (b0 == 0xE2) {
            const unsigned b1 = at(i + 1), b2 = at(i + 2);
            if (b1 == 0x80 && ((b2 >= 0x80 && b2 <= 0x8B) || b2 == 0xA8 || b2 == 0xA9 || b2 == 0xAF)) return true;
            if (b1 == 0x81 && b2 == 0x9F) return true;
        }
        if (b0 == 0xE3 && at(i + 1) == 0x80 && at(i + 2) == 0x80) return true;
    }
    return false;
}

inline std::vector<std::string> tokenize(const std::string& line) {
    std::istringstream is(line);
    is.imbue(std::locale::classic());
    std::vector<std::string> out;
    std::string tok;
    while (is >> tok) out.push_back(tok);
    return out;
}

}  // namespace detail

/// Locale-independent strict number parser (rejects trailing garbage, NaN, Inf).
inline bool parseNumber(const std::string& text, double& out) {
    std::istringstream is(text);
    is.imbue(std::locale::classic());
    double v = 0.0;
    is >> v;
    if (is.fail()) return false;
    char c = 0;
    while (is.get(c)) {
        if (!std::isspace(static_cast<unsigned char>(c))) return false;
    }
    if (!std::isfinite(v)) return false;
    out = v;
    return true;
}

struct Resistor {
    std::string name;
    double ohms = 0.0;
};

inline bool operator==(const Resistor& a, const Resistor& b) { return a.name == b.name && a.ohms == b.ohms; }
inline bool operator!=(const Resistor& a, const Resistor& b) { return !(a == b); }

struct ResistorResult {
    std::string name;
    double resistance = 0.0;
    double voltage = 0.0;
    double current = 0.0;
    double power = 0.0;
};

struct AnalysisResult {
    Topology topology = Topology::Series;
    double sourceVoltage = 0.0;
    double equivalentResistance = 0.0;
    double totalCurrent = 0.0;
    double totalPower = 0.0;
    std::vector<ResistorResult> items;
    double sumVoltage = 0.0;
    double sumCurrent = 0.0;
    double sumPower = 0.0;
    bool voltageLawOk = false;  // series: sum(Vi)=Vs ; parallel: every Vi=Vs
    bool currentLawOk = false;  // parallel: sum(Ii)=Itotal ; series: every Ii=Itotal
    bool powerLawOk = false;    // sum(Pi)=Ptotal
    bool allLawsOk() const { return voltageLawOk && currentLawOk && powerLawOk; }
};

class Circuit {
public:
    Circuit() = default;

    double voltage() const { return voltage_; }
    Topology topology() const { return topology_; }
    const std::vector<Resistor>& resistors() const { return resistors_; }
    std::size_t size() const { return resistors_.size(); }

    // ---- validation (static, throw CircuitError) ----
    static void validateVoltage(double v) {
        if (!std::isfinite(v) || v < kMinVoltage || v > kMaxVoltage)
            throw CircuitError("Source voltage must be a real number in [0, 1e6] V (got " +
                               (std::isfinite(v) ? detail::formatNumber(v) : std::string("non-finite")) + ").");
    }

    static void validateResistance(double r) {
        if (!std::isfinite(r) || r < kMinResistance || r > kMaxResistance)
            throw CircuitError("Resistance must be in [0.001, 1e12] ohm (got " +
                               (std::isfinite(r) ? detail::formatNumber(r) : std::string("non-finite")) + ").");
    }

    static void validateName(const std::string& name) {
        if (name.empty()) throw CircuitError("Resistor name must not be empty.");
        if (name.size() > kMaxNameLength)
            throw CircuitError("Resistor name must be at most 64 bytes long.");
        for (char ch : name) {
            const unsigned char u = static_cast<unsigned char>(ch);
            if (std::isspace(u) || u < 0x20 || u == 0x7F)
                throw CircuitError("Resistor name must not contain whitespace or control characters.");
        }
        if (detail::hasUnicodeSpace(name))
            throw CircuitError("Resistor name must not contain whitespace characters.");
    }

    // ---- mutation: every operation validates first, then commits (strong guarantee) ----
    void setVoltage(double v) {
        validateVoltage(v);
        voltage_ = v;
    }

    void setTopology(Topology t) { topology_ = t; }

    void addResistor(const std::string& name, double ohms) {
        validateName(name);
        validateResistance(ohms);
        if (resistors_.size() >= kMaxResistors)
            throw CircuitError("A circuit can hold at most 1000 resistors.");
        if (indexOf(name) != npos) throw CircuitError("Duplicate resistor name '" + name + "'.");
        resistors_.push_back(Resistor{name, ohms});
    }

    void updateResistor(std::size_t index, const std::string& name, double ohms) {
        if (index >= resistors_.size()) throw CircuitError("Resistor index out of range.");
        validateName(name);
        validateResistance(ohms);
        const std::size_t other = indexOf(name);
        if (other != npos && other != index) throw CircuitError("Duplicate resistor name '" + name + "'.");
        resistors_[index] = Resistor{name, ohms};
    }

    void removeResistor(std::size_t index) {
        if (index >= resistors_.size()) throw CircuitError("Resistor index out of range.");
        resistors_.erase(resistors_.begin() + static_cast<std::ptrdiff_t>(index));
    }

    void clear() {
        voltage_ = 0.0;
        topology_ = Topology::Series;
        resistors_.clear();
    }

    bool hasName(const std::string& name) const { return indexOf(name) != npos; }

    // ---- analysis ----
    AnalysisResult analyze() const {
        if (resistors_.size() < kMinResistors)
            throw CircuitError("The circuit needs at least one resistor before it can be analyzed.");

        AnalysisResult res;
        res.topology = topology_;
        res.sourceVoltage = voltage_;
        res.items.reserve(resistors_.size());

        if (topology_ == Topology::Series) {
            double req = 0.0;
            for (const Resistor& r : resistors_) req += r.ohms;
            res.equivalentResistance = req;
            res.totalCurrent = voltage_ / req;
            for (const Resistor& r : resistors_) {
                ResistorResult it;
                it.name = r.name;
                it.resistance = r.ohms;
                it.current = res.totalCurrent;
                it.voltage = res.totalCurrent * r.ohms;
                it.power = it.voltage * it.current;
                res.items.push_back(std::move(it));
            }
        } else {
            double g = 0.0;
            for (const Resistor& r : resistors_) g += 1.0 / r.ohms;
            res.equivalentResistance = 1.0 / g;
            res.totalCurrent = voltage_ / res.equivalentResistance;
            for (const Resistor& r : resistors_) {
                ResistorResult it;
                it.name = r.name;
                it.resistance = r.ohms;
                it.voltage = voltage_;
                it.current = voltage_ / r.ohms;
                it.power = it.voltage * it.current;
                res.items.push_back(std::move(it));
            }
        }
        res.totalPower = voltage_ * res.totalCurrent;

        for (const ResistorResult& it : res.items) {
            res.sumVoltage += it.voltage;
            res.sumCurrent += it.current;
            res.sumPower += it.power;
        }

        const double tol = kConservationTolerance;
        bool eachV = true, eachI = true;
        for (const ResistorResult& it : res.items) {
            eachV = eachV && detail::nearlyEqual(it.voltage, voltage_, tol);
            eachI = eachI && detail::nearlyEqual(it.current, res.totalCurrent, tol);
        }
        if (topology_ == Topology::Series) {
            res.voltageLawOk = detail::nearlyEqual(res.sumVoltage, voltage_, tol);
            res.currentLawOk = eachI;
        } else {
            res.voltageLawOk = eachV;
            res.currentLawOk = detail::nearlyEqual(res.sumCurrent, res.totalCurrent, tol);
        }
        res.powerLawOk = detail::nearlyEqual(res.sumPower, res.totalPower, tol);
        return res;
    }

    // ---- persistence ----
    std::string toText() const {
        std::ostringstream os;
        os.imbue(std::locale::classic());
        os << "ELECTROLAB_CIRCUIT 1\n";
        os << "VOLTAGE " << detail::formatNumber(voltage_) << "\n";
        os << "TOPOLOGY " << topologyToChar(topology_) << "\n";
        os << "COUNT " << resistors_.size() << "\n";
        for (const Resistor& r : resistors_) os << "R " << r.name << " " << detail::formatNumber(r.ohms) << "\n";
        os << "END\n";
        return os.str();
    }

    /// Parses the text format. Throws CircuitError (with line number) on any problem.
    static Circuit fromText(const std::string& text) {
        struct Line {
            std::size_t no;
            std::vector<std::string> tok;
        };
        std::vector<Line> lines;
        {
            std::istringstream is(text);
            std::string raw;
            std::size_t no = 0;
            while (std::getline(is, raw)) {
                ++no;
                if (!raw.empty() && raw.back() == '\r') raw.pop_back();
                std::vector<std::string> tok = detail::tokenize(raw);
                if (!tok.empty()) lines.push_back(Line{no, std::move(tok)});
            }
        }
        if (lines.empty()) throw CircuitError("File is empty or incomplete.");

        std::size_t pos = 0;
        auto fail = [](std::size_t no, const std::string& msg) {
            throw CircuitError("Line " + std::to_string(no) + ": " + msg);
        };
        auto next = [&]() -> const Line& {
            if (pos >= lines.size()) throw CircuitError("Unexpected end of file: the file is incomplete or corrupted.");
            return lines[pos++];
        };

        Circuit c;
        {
            const Line& l = next();
            if (l.tok.size() != 2 || l.tok[0] != "ELECTROLAB_CIRCUIT" || l.tok[1] != "1")
                fail(l.no, "missing or unsupported header (expected 'ELECTROLAB_CIRCUIT 1').");
        }
        {
            const Line& l = next();
            double v = 0.0;
            if (l.tok.size() != 2 || l.tok[0] != "VOLTAGE") fail(l.no, "expected 'VOLTAGE <value>'.");
            if (!parseNumber(l.tok[1], v)) fail(l.no, "invalid voltage value '" + l.tok[1] + "'.");
            try {
                c.setVoltage(v);
            } catch (const CircuitError& e) {
                fail(l.no, e.what());
            }
        }
        {
            const Line& l = next();
            if (l.tok.size() != 2 || l.tok[0] != "TOPOLOGY" || l.tok[1].size() != 1)
                fail(l.no, "expected 'TOPOLOGY S' or 'TOPOLOGY P'.");
            try {
                c.setTopology(topologyFromChar(l.tok[1][0]));
            } catch (const CircuitError& e) {
                fail(l.no, e.what());
            }
        }
        std::size_t count = 0;
        {
            const Line& l = next();
            if (l.tok.size() != 2 || l.tok[0] != "COUNT") fail(l.no, "expected 'COUNT <n>'.");
            const std::string& s = l.tok[1];
            bool digits = !s.empty() && s.size() <= 5;
            for (char ch : s) digits = digits && ch >= '0' && ch <= '9';
            if (!digits) fail(l.no, "invalid resistor count '" + s + "'.");
            count = static_cast<std::size_t>(std::stoul(s));
            if (count < kMinResistors || count > kMaxResistors) fail(l.no, "resistor count must be in [1, 1000].");
        }
        for (std::size_t i = 0; i < count; ++i) {
            const Line& l = next();
            double ohms = 0.0;
            if (l.tok.size() != 3 || l.tok[0] != "R") fail(l.no, "expected 'R <name> <ohms>'.");
            if (!parseNumber(l.tok[2], ohms)) fail(l.no, "invalid resistance value '" + l.tok[2] + "'.");
            try {
                c.addResistor(l.tok[1], ohms);
            } catch (const CircuitError& e) {
                fail(l.no, e.what());
            }
        }
        {
            const Line& l = next();
            if (l.tok.size() != 1 || l.tok[0] != "END") fail(l.no, "expected 'END'.");
        }
        if (pos != lines.size()) fail(lines[pos].no, "unexpected data after 'END'.");
        return c;
    }

    static Circuit fromFile(const std::filesystem::path& path) {
        std::ifstream in(path, std::ios::binary);
        if (!in) throw CircuitError("Cannot open file '" + path.string() + "' for reading.");
        std::string content;
        char buf[4096];
        while (in.read(buf, sizeof buf) || in.gcount() > 0) {
            content.append(buf, static_cast<std::size_t>(in.gcount()));
            if (content.size() > kMaxFileBytes) throw CircuitError("File is too large to be a valid circuit file.");
        }
        if (in.bad()) throw CircuitError("I/O error while reading '" + path.string() + "'.");
        return fromText(content);
    }

    /// Writes via a temporary file + rename so a failed save never corrupts an existing file.
    void save(const std::filesystem::path& path) const {
        if (resistors_.size() < kMinResistors)
            throw CircuitError("Cannot save an empty circuit: add at least one resistor first.");
        const std::string data = toText();
        std::filesystem::path tmp = path;
        tmp += ".tmp";
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            if (!out) throw CircuitError("Cannot create file '" + tmp.string() + "' for writing.");
            out.write(data.data(), static_cast<std::streamsize>(data.size()));
            out.flush();
            if (!out) {
                out.close();
                std::error_code ec;
                std::filesystem::remove(tmp, ec);
                throw CircuitError("I/O error while writing '" + path.string() + "'.");
            }
        }
        std::error_code ec;
        std::filesystem::rename(tmp, path, ec);
        if (ec) {
            std::error_code ec2;
            std::filesystem::remove(tmp, ec2);
            throw CircuitError("Cannot write '" + path.string() + "': " + ec.message());
        }
    }

    /// Transactional load: on any error *this is left completely untouched.
    void load(const std::filesystem::path& path) {
        Circuit loaded = fromFile(path);
        *this = std::move(loaded);
    }

    bool operator==(const Circuit& o) const {
        return voltage_ == o.voltage_ && topology_ == o.topology_ && resistors_ == o.resistors_;
    }
    bool operator!=(const Circuit& o) const { return !(*this == o); }

private:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    std::size_t indexOf(const std::string& name) const {
        for (std::size_t i = 0; i < resistors_.size(); ++i)
            if (resistors_[i].name == name) return i;
        return npos;
    }

    double voltage_ = 0.0;
    Topology topology_ = Topology::Series;
    std::vector<Resistor> resistors_;
};

}  // namespace electrolab

#endif  // ELECTROLAB_CIRCUIT_HPP
