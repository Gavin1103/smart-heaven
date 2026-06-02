# Research: Reflow Oven Thermal Profile for the Bridge PCB

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** May 27, 2026  
**Version:** 1.0 <br>
**Classification:** Internal <br>
**Company**: Smart Heaven B.V.

---


<!-- TOC -->
* [1. Introduction](#1-introduction)
  * [1.1 Problem Statement](#11-problem-statement)
  * [1.2 Research Questions](#12-research-questions)
  * [1.3 Method](#13-method)
* [2. Where Reflow Data Lives (and Where It Hides)](#2-where-reflow-data-lives-and-where-it-hides)
  * [2.1 The governing standards](#21-the-governing-standards)
  * [2.2 Common points of confusion](#22-common-points-of-confusion)
  * [2.3 Findings](#23-findings)
* [3. Component-by-Component Audit](#3-component-by-component-audit)
  * [3.1 BOM Reflow Classification](#31-bom-reflow-classification)
  * [3.2 Findings](#32-findings)
* [4. The Selected Reflow Profile](#4-the-selected-reflow-profile)
  * [4.1 Lead-Free (SAC305) Profile Zones](#41-lead-free-sac305-profile-zones)
  * [4.2 The binding constraint: ceramic capacitors](#42-the-binding-constraint-ceramic-capacitors)
  * [4.3 Findings](#43-findings)
* [5. Solder Paste Selection](#5-solder-paste-selection)
  * [5.1 The role of paste in the reflow profile](#51-the-role-of-paste-in-the-reflow-profile)
  * [5.2 Paste Options](#52-paste-options)
  * [5.3 Findings](#53-findings)
* [6. Assembly Workflow](#6-assembly-workflow)
  * [6.1 Purpose of the workflow](#61-purpose-of-the-workflow)
  * [6.2 Step-by-step procedure](#62-step-by-step-procedure)
  * [6.3 Findings](#63-findings)
* [7. Synthesis](#7-synthesis)
* [8. References](#8-references)
<!-- TOC -->

---

## 1. Introduction

The bridge controller is being migrated from a breadboard prototype to a custom PCB that integrates the I2C node
electronics — an MCP23017 GPIO expander, a PCA9685 PWM driver, an SN74HC595 shift register, BSS138 level-shifters, an
AP63200 buck regulator, and the associated passive components. Assembly will use a **reflow oven** rather than hand
soldering for the surface-mount devices (SMD).

A reflow oven applies a single, time-controlled temperature curve to the whole board at once. Before committing to a
build, the assembler must confirm that one curve can safely solder *every* part — or determine which parts need a
different treatment. This research establishes where reflow specifications are documented, audits all 16 components on
the bill of materials (BOM), and derives a single profile that satisfies the entire board.

### 1.1 Problem Statement

The initial concern was whether the BOM contains components with **conflicting thermal profiles**, which would force
multiple oven passes. Multiple reflow cycles are undesirable: each pass adds thermal stress, promotes intermetallic
layer growth on the copper pads, and increases the risk of damaging or de-soldering already-placed parts.

The difficulty is that reflow data is **not presented uniformly** across manufacturers. Some datasheets print a full
profile graph, others reference an external packaging specification, and others omit soldering data entirely and defer
to an industry standard. Distinguishing a true thermal limit from an *operating* temperature rating, and a reflow
*profile* from a reflow *footprint*, is a common source of error for first-time PCB builders.

### 1.2 Research Questions

**Main Research Question**  
Can the entire bridge PCB BOM be soldered in a single reflow oven pass, and what profile should that pass use?

**Sub-questions**

1. Where is reflow/soldering data documented for each component, and which standards govern it?
2. Which BOM items are reflow-compatible SMD, and which must be excluded from the oven?
3. What single thermal profile (and matching solder paste) satisfies every reflow-compatible part?

### 1.3 Method

Each of the 16 BOM line items was traced to its manufacturer datasheet. Datasheets were searched for the keywords
*"reflow"*, *"soldering"*, *"profile"*, *"IPC/JEDEC"*, and *"J-STD-020"*. For each part the following were recorded: the
package type, whether an explicit profile is printed or a standard is referenced, the maximum peak body temperature, and
whether the part is surface-mount (oven) or through-hole (hand-soldered). Findings were cross-checked against the two
governing industry standards (§2.1).

---

## 2. Where Reflow Data Lives (and Where It Hides)

Manufacturers document reflow limits in one of three ways:

1. **Explicit profile/graph in the part datasheet** — e.g. NXP (PCA9685, §15), Bourns (SRN6045TA, p.2), Littelfuse
   (1206L200SL, p.5), Kyocera-AVX (AutoMLCC soldering profile).
2. **A reference to a master Packaging Specification** — e.g. Microchip's MCP23017 points to the company-wide packaging
   document rather than repeating the curve in every datasheet.
3. **Only an Absolute-Maximum line, deferring to a standard** — e.g. Texas Instruments (SN74HC595) and Diodes Inc.
   (AP63200) list `Lead Temperature (soldering, 10 s): +260 °C` and rely on IPC/JEDEC J-STD-020.

### 2.1 The governing standards

Two standards cover the entire BOM, and they harmonise:

- **IPC/JEDEC J-STD-020** — the global semiconductor/component lead-free reflow standard. Defines the Moisture
  Sensitivity Level (MSL) classification and the peak body temperature (≈245–260 °C depending on package volume).
- **IEC 61760-1** — the international (European-origin) standard for SMD mounting and solderability, cited by Vishay for
  its CRCW/RCA resistors.

Both define functionally identical lead-free reflow boundaries with a peak ceiling of **260 °C**, so a profile that
satisfies one satisfies the other.

### 2.2 Common points of confusion

- **Operating temperature ≠ soldering temperature.** A line such as `−40 °C to +125 °C` is the *operating ambient*
  range (chip powered, in the field). It does not constrain reflow. The relevant figures are *Storage Temperature*
  (e.g. `−65 °C to +150 °C`) and *Lead/Peak Body Temperature (soldering)* (`+260 °C`). During reflow the part is
  unpowered and above 200 °C only for ~60–90 s, which silicon tolerates easily.
- **Reflow profile ≠ reflow footprint.** The "Reflow soldering footprint" in the Nexperia BSS138 datasheet is the
  *copper-pad geometry* used in PCB layout — not an oven curve. Modern EDA tools (KiCad, EasyEDA, Altium) supply the
  standard SOT-23 footprint automatically.

### 2.3 Findings

Reflow thermal data across the Bridge PCB BOM is documented through three different routes — explicit profile graphs,
references to manufacturer packaging specifications, and absolute-maximum entries that defer to J-STD-020 or IEC 61760-1
— but all three converge on the same 260 °C lead-free ceiling. Because the two governing standards are functionally
harmonised, any component that references either one is compatible with the other. The BOM can therefore be evaluated
against a single thermal limit rather than a patchwork of manufacturer-specific profiles, which is the prerequisite for
the component-by-component classification in §3 (see Table 1).

---

## 3. Component-by-Component Audit

With the governing standards and common pitfalls established, every part on the 16-part BOM can be classified. The goal
is to determine which components are oven-compatible, which must bypass the oven entirely, and whether the SMD parts
share a single thermal limit or require separate oven passes.

### 3.1 BOM Reflow Classification

Table 1 records each part's package type, the source that documents its reflow limit — an explicit datasheet graph, a
manufacturer packaging specification, or a deferral to J-STD-020 or IEC 61760-1 — the maximum peak body temperature,
and the process that applies.

**Table 1:** BOM Reflow Classification

| #  | Part number          | Function / package                    | Reflow source                            | Max peak   | Process          |
|----|----------------------|---------------------------------------|------------------------------------------|------------|------------------|
| 1  | MCP23017-E/SO        | I2C GPIO expander (SOIC-28)           | Microchip packaging spec → J-STD-020     | 260 °C     | Oven             |
| 2  | PCA9685PW118         | 16-ch PWM driver (TSSOP-28)           | Explicit graph, datasheet §15            | 250/260 °C | Oven             |
| 3  | SN74HC595DR          | 8-bit shift register (SOIC)           | Abs-max lead temp → J-STD-020            | 260 °C     | Oven             |
| 4  | AP63200WU-7          | Buck regulator (TSOT-26)              | Abs-max lead temp → J-STD-020            | 260 °C     | Oven             |
| 5  | BSS138BK215          | MOSFET / level-shifter (SOT-23)       | J-STD-020 (footprint ≠ profile)          | 260 °C     | Oven             |
| 6  | S3A-E3-9AT           | Power rectifier diode (DO-214AB/SMC)  | MSL-1, J-STD-020                         | 260 °C     | Oven             |
| 7  | 1206L200SLYR         | Resettable PTC fuse (1206)            | Explicit table, datasheet p.5            | 260 °C     | Oven             |
| 8  | SRN6045TA-100M       | 10 µH power inductor                  | Explicit graph, datasheet p.2            | 245/260 °C | Oven             |
| 9  | RCA120610K0FKEAHP    | 10 kΩ resistor (1206, automotive)     | IEC 61760-1                              | 260 °C     | Oven             |
| 10 | CRCW12067K68FKEA     | 7.68 kΩ resistor (1206)               | IEC 61760-1                              | 260 °C     | Oven             |
| 11 | CRCW120640K2FKEA     | 40.2 kΩ resistor (1206)               | IEC 61760-1                              | 260 °C     | Oven             |
| 12 | 12065C104J4Z2A       | 0.1 µF MLCC (1206, X7R)               | Kyocera-AVX AutoMLCC profile             | 260 °C     | Oven (slow ramp) |
| 13 | 1206YC226MAT2A       | 22 µF MLCC (1206, X7R)                | Kyocera-AVX AutoMLCC profile             | 260 °C     | Oven (slow ramp) |
| 14 | GXT31CR6YA106KE01L   | 10 µF MLCC (1206, AEC-Q200 GXT)       | Standard MLCC (PDF hidden in SimSurfing) | 260 °C     | Oven (slow ramp) |
| 15 | EEU-FS1V102LB        | 1000 µF radial electrolytic (**THT**) | Liquid electrolyte — not reflowable      | —          | **Hand-solder**  |
| 16 | 2-pin screw terminal | 5.08 mm connector block (**THT**)     | Plastic housing warps in oven            | —          | **Hand-solder**  |

As shown in Table 1, fourteen of the sixteen entries share a 260 °C maximum peak body temperature under J-STD-020 or
IEC 61760-1. The two exceptions — the radial electrolytic capacitor (row 15) and the screw terminal (row 16) — are
through-hole parts whose construction materials cannot survive oven temperatures, and are the only parts marked
"Hand-solder."

### 3.2 Findings

Of the 16 components, **14 are surface-mount and share a 260 °C maximum peak body temperature** under either J-STD-020
or IEC 61760-1 — there is **no thermal conflict** between them. The only two exceptions are **through-hole**: the
Panasonic radial electrolytic capacitor (liquid electrolyte will vent/dry out in the oven) and the screw terminal block
(plastic housing warps). These must bypass the oven entirely. No SMD part requires a separate profile, so **a single
reflow pass is sufficient**.

---

## 4. The Selected Reflow Profile

Because all SMD parts tolerate 260 °C, the profile is dictated by the **solder paste** rather than by any single
component. Standard lead-free SAC305 paste liquefies at **217 °C**; the profile must clear that point, peak comfortably
below the 260 °C ceiling, and ramp gently enough to protect the ceramic capacitors.

### 4.1 Lead-Free (SAC305) Profile Zones

Table 2 defines the four zones of the selected reflow profile, giving the target condition for each zone and the
engineering rationale behind it.

**Table 2:** Lead-Free (SAC305) Profile Zones

| Zone    | Target                                                    | Rationale                                                       |
|---------|-----------------------------------------------------------|-----------------------------------------------------------------|
| Preheat | Ramp 1–2 °C/s up to ~150 °C                               | Slow ramp prevents thermal shock / cracked MLCCs                |
| Soak    | 150–200 °C for 60–120 s                                   | Equalises board temperature, activates flux                     |
| Reflow  | Peak **240–245 °C**, 10–20 s at peak; ≥217 °C for 40–90 s | Melts and wets the solder; stays below 260 °C limit             |
| Cooling | ≤ 4 °C/s (never exceed 6 °C/s)                            | Forms strong joints without snapping them via rapid contraction |

The four zones form a continuous, controlled ramp: a slow rise to activate the flux and equalise board temperature, a
dwell that completes flux activation, a brief peak above the solder liquidus to wet and form the joints, and a
controlled cool-down that solidifies them without mechanical stress on the solder or the component bodies.

### 4.2 The binding constraint: ceramic capacitors

The strictest single requirement on the board comes from the MLCC capacitors (Kyocera-AVX and Murata). Ceramic is
glass-like and cracks under thermal shock, so the manufacturers mandate a preheat ramp of **≤ 3 °C/s** and a controlled
cool-down. Targeting **≤ 2 °C/s** on the ramp and ≤ 4 °C/s on cool-down keeps the most sensitive parts safe while
remaining within every other component's allowance — making the ceramic-capacitor limit, not the ICs, the binding
constraint on the profile.

### 4.3 Findings

A standard lead-free SAC305 profile — preheat at 1–2 °C/s to ~150 °C, soak at 150–200 °C for 60–120 s, peak at
240–245 °C for 10–20 s with ≥ 217 °C for 40–90 s, and cool at ≤ 4 °C/s — satisfies every SMD component on the board
while remaining comfortably below the 260 °C ceiling. The binding constraint is not any IC but the MLCC capacitors:
their glass-like bodies crack under thermal shock, so the ramp rate is held to ≤ 2 °C/s and the cool-down to
≤ 4 °C/s. Staying within those limits automatically keeps every other component within its own allowance.

---

## 5. Solder Paste Selection

### 5.1 The role of paste in the reflow profile

The reflow profile in §4 was designed around the solder paste's thermal characteristics — the oven must clear the
paste's liquidus to form the joints, stay below the component ceiling, and ramp gently enough for the ceramics. Paste
selection and profile selection are therefore inseparable: changing the alloy changes the liquidus and forces a
profile re-tune. This section evaluates the two lead-free alloys available in a university or makerspace environment
and identifies which matches the profile derived in §7.

### 5.2 Paste Options

Two lead-free alloys are in common use in educational reflow environments. Table 3 compares their key thermal and
mechanical properties against the requirements of the Bridge PCB assembly.

**Table 3:** Paste Options

| Option            | Alloy        | Melting point | Peak profile | Trade-off                                 |
|-------------------|--------------|---------------|--------------|-------------------------------------------|
| **SAC305** (rec.) | Sn / Ag / Cu | 217 °C        | 240–245 °C   | Industry standard; strong, durable joints |
| Sn42/Bi58 (alt.)  | Sn / Bi      | 138 °C        | ~165–170 °C  | Lower oven demand, but brittle joints     |

SAC305 is the alloy around which the profile in Table 2 was designed: its 217 °C liquidus places the peak zone at
240–245 °C, comfortably above the liquidus and 15–20 °C below the 260 °C component ceiling. Sn42/Bi58 liquefies at
138 °C, which would require re-specifying the oven to peak near 170 °C — outside the specification in Table 2 — and
produces measurably more brittle joints under mechanical stress.

> **Practical note:** University/makerspace labs almost always stock lead-free **SAC305** (often refrigerated). Confirm
> the label reads "Lead-Free / Pb-Free / RoHS" and "SAC305" (or `Sn96.5/Ag3.0/Cu0.5`). Let refrigerated paste reach room
> temperature ~30–60 min before stencilling to avoid condensation-induced splatter. If only Sn42/Bi58 is available, the
> oven profile must be re-tuned to peak ~170 °C.

### 5.3 Findings

SAC305, specified as "No-Clean", Type 3 or Type 4, is the correct paste for the Bridge PCB. It is the alloy the
profile in Table 2 was derived for, its 217 °C liquidus and 240–245 °C peak remain inside every component's allowance, and it
produces stronger, more durable joints than the bismuth-based alternative. "No-Clean" leaves a non-corrosive flux
residue that is safe to leave in place (optional IPA clean-up); Type 4 has finer solder spheres suited to fine-pitch IC
leads. If the assembly environment stocks only Sn42/Bi58, the entire oven profile must be re-specified to a ~170 °C
peak, making paste selection the first decision in the workflow rather than an afterthought.

---

## 6. Assembly Workflow

### 6.1 Purpose of the workflow

The procedure is designed to assemble the Bridge PCB in a single, uninterrupted oven pass for all SMD parts, with the
two through-hole components deferred to hand-soldering afterward. This order ensures the oven step is not repeated —
which would add cumulative thermal stress to already-soldered joints — and that the through-hole parts, which cannot
survive oven temperatures, are never exposed to them. Completing the SMD reflow before hand-soldering also prevents the
iron from disturbing oven-formed joints.

### 6.2 Step-by-step procedure

1. **Stencil & paste** — apply SAC305 to the SMD pads only.
2. **Place** all 14 SMD parts (ICs, MOSFETs, diode, fuse, inductor, resistors, capacitors).
3. **Reflow — single pass** — run the profile from Table 2 (peak 240–245 °C, ramp ≤ 2 °C/s).
4. **Cool** the board naturally (≤ 4 °C/s).
5. **Hand-solder the 2 through-hole parts** — the Panasonic radial electrolytic capacitor and the 2-pin screw terminal,
   using a soldering iron. Keep the iron tip off nearby ceramic capacitor bodies to avoid cracking them.

### 6.3 Findings

The five-step procedure consolidates all 14 SMD components into a single oven pass, reducing cumulative thermal stress
to the minimum possible while keeping the process consistent with the profile specified in §4. The two through-hole
parts — the radial electrolytic capacitor and the screw terminal — are deliberately deferred to hand-soldering, so they
are never exposed to the oven. The critical risk in step 5 is heat transfer to nearby MLCC bodies: a localised
iron-tip overshoot at that stage could crack a capacitor whose oven-formed joint is already good, so the iron must
be kept clear of ceramic component bodies throughout the through-hole work.

---

## 7. Synthesis

The audit confirms the BOM is **thermally homogeneous for reflow**: every surface-mount part — whether its datasheet
prints a full graph (NXP, Bourns, Littelfuse, Kyocera), references a master packaging spec (Microchip), or merely lists
an absolute-maximum lead temperature (TI, Diodes Inc.) — converges on the same **260 °C J-STD-020 / IEC 61760-1**
lead-free limit. Consequently:

- **One reflow pass** suffices for all 14 SMD components; multiple oven loops are unnecessary and would only add stress.
- The profile is set by the **SAC305 paste** (peak 240–245 °C), with the **ceramic-capacitor ramp limit (≤ 2 °C/s)** as
  the binding constraint.
- The **two through-hole parts are hand-soldered afterward**, never reflowed.

The single most useful conceptual takeaways for future boards are that an *operating* temperature rating is not a
soldering limit, and a reflow *footprint* is not a reflow *profile* — conflating either leads to wasted datasheet hunts
or damaged parts.

---

## 8. References

All references and citations in this report follow APA 7th edition.

* Bourns. (n.d.). *SRN6045TA semi-shielded power inductors datasheet (Soldering Profile, p.2)*. Retrieved May 27, 2026,
  from https://nl.mouser.com/datasheet/3/40/1/srn6045ta.pdf
* Diodes Incorporated. (n.d.). *AP63200/AP63201/AP63203 buck regulator datasheet*. Retrieved May 27, 2026.
* International Electrotechnical Commission. (2017). *IEC 61760-1: Surface mounting technology — Part 1: Standard method
  for the specification of surface mounting components (SMDs)*. Retrieved May 27, 2026, from https://webstore.iec.ch/publication/26023
* IPC & JEDEC. (2014). *J-STD-020E: Moisture/reflow sensitivity classification for nonhermetic surface mount devices*.
  Retrieved May 27, 2026, from https://www.jedec.org/standards-documents/docs/j-std-020e
* Kyocera-AVX. (n.d.). *Automotive MLCC (AutoMLCC) packaging & soldering recommendations*. Retrieved May 27, 2026,
  from https://datasheets.kyocera-avx.com/AutoMLCC.pdf
* Littelfuse. (n.d.). *1206L series resettable PTC datasheet (Soldering Parameters, p.5)*. Retrieved May 27, 2026.
* Microchip Technology. (n.d.). *MCP23017/MCP23S17 datasheet (DS20001952)*. Retrieved May 27, 2026,
  from https://nl.mouser.com/datasheet/3/282/1/MCP23017-Data-Sheet-DS20001952.pdf
* Nexperia. (n.d.). *BSS138BK N-channel MOSFET datasheet*. Retrieved May 27, 2026,
  from https://assets.nexperia.com/documents/data-sheet/BSS138BK.pdf
* NXP Semiconductors. (n.d.). *PCA9685 — 16-channel, 12-bit PWM Fm+ I²C-bus LED controller (§15 Soldering of SMD
  packages)*. Retrieved May 27, 2026, from https://nl.mouser.com/datasheet/3/118/1/PCA9685.pdf
* Texas Instruments. (n.d.). *SN54HC595, SN74HC595 8-bit shift registers datasheet*. Retrieved May 27, 2026,
  from https://www.ti.com/lit/ds/symlink/sn54hc595.pdf
* Vishay. (n.d.). *CRCW e3 / D-CRCW e3 thick-film chip resistors datasheet*. Retrieved May 27, 2026,
  from https://www.vishay.com/docs/20035/dcrcwe3.pdf
* Vishay. (n.d.). *S3A through S3M surface-mount rectifiers datasheet*. Retrieved May 27, 2026,
  from https://www.vishay.com/docs/88713/s3a.pdf
