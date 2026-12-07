# ElectroLab — Analysis Algorithm

ElectroLab analyses a single DC source `V` (0 … 1e6 V) feeding `n` resistors
(1 … 1000, each 0.001 … 1e12 Ω) that are **all in series (S)** or **all in parallel (P)**.
Ohm's law is the only physical law used:

    V = I · R        P = V · I = I² · R = V² / R

## Series (S)

The same current flows through every resistor.

    R_eq    = Σ R_i
    I_total = V / R_eq
    I_i     = I_total
    V_i     = I_total · R_i
    P_i     = V_i · I_i
    P_total = V · I_total

Conservation checks: `Σ V_i = V`, every `I_i = I_total`, `Σ P_i = P_total`.

## Parallel (P)

Every resistor sees the full source voltage.

    1 / R_eq = Σ (1 / R_i)
    I_total  = V / R_eq
    V_i      = V
    I_i      = V / R_i
    P_i      = V_i · I_i
    P_total  = V · I_total

Conservation checks: every `V_i = V`, `Σ I_i = I_total`, `Σ P_i = P_total`.

## Numerical control

* All values are IEEE-754 `double`. The totals (`R_eq`, `I_total`, `P_total`) are computed
  independently of the per-resistor values, so the conservation checks are genuine.
* Two numbers `a`, `b` are "equal" when `|a − b| ≤ 1e-9 · max(|a|, |b|)` (pure relative
  tolerance, so tiny currents such as 1.2e-11 A are still checked meaningfully; `0 = 0` passes).
* Worst-case ranges are safe: 1000 · 1e12 = 1e15 Ω (series), 1e-3 / 1000 = 1e-6 Ω (parallel),
  and 1e6 V / 1e-6 Ω = 1e12 A, all far inside `double` range.

## Validation rules

| Item | Rule |
|---|---|
| Source voltage | finite real, `[0, 1e6]` V |
| Topology | `S` or `P` |
| Resistor count | `1 … 1000` |
| Resistance | finite real, `[0.001, 1e12]` Ω |
| Resistor name | non-empty, ≤ 64 bytes, unique, no whitespace/control characters (ASCII or Unicode spaces such as NBSP); UTF-8 names are allowed |

## Transactional safety

* `setVoltage`, `addResistor`, `updateResistor`, `removeResistor` validate **before** changing
  anything (strong exception guarantee): a rejected operation leaves the circuit untouched.
* `Circuit::load(path)` parses the whole file into a **temporary** `Circuit`, validating every
  line, and only then move-assigns it. Any error (missing file, truncated file, bad number,
  duplicate name, out-of-range value, trailing data) throws `CircuitError` with a line number
  and the in-memory circuit stays intact.
* `Circuit::save(path)` writes `path.tmp` and renames it over `path`, so a failed save never
  corrupts an existing file.

## File format (`circuit.txt`)

    ELECTROLAB_CIRCUIT 1
    VOLTAGE 12
    TOPOLOGY S
    COUNT 2
    R R1 100
    R R2 200
    END

Numbers are written with 17 significant digits (exact round-trip) in the C locale. The explicit
`COUNT` and `END` lines let the loader detect truncated files.
