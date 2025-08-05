# RISC-V CPU Simulator (C++)

This project is a **RISC-V CPU simulator** implemented in **C++**, designed to simulate a basic 5-stage instruction cycle: **Fetch, Decode, Execute, Memory, and Writeback**. It supports multiple RISC-V instruction types (R, I, S, SB, UJ) and includes control signals, register file management, and memory operations.

---

## 🔑 Features
- Implements a simplified **RISC-V CPU pipeline**:
  - **Fetch → Decode → Execute → Memory → Writeback**
- Supports major RISC-V instruction types:
  - **R-type (ADD, SUB, OR, AND, etc.)**
  - **I-type (ADDI, LW, JALR, etc.)**
  - **S-type (SW, SH, SB)**
  - **SB-type (BEQ, BNE, BLT, BGE)**
  - **UJ-type (JAL)**
- Includes:
  - **Register file (x0–x31)**
  - **Data memory simulation**
  - **Control unit logic**
  - **Clock cycle counting**
- Reads binary instructions from text files (e.g., `sample_part1.txt`).
- Displays detailed step-by-step execution logs for debugging and educational purposes.

---

## 🛠 Tech Stack
- **Language:** C++ (C++11 or later)
- **Concepts:** CPU Architecture, Instruction Decoding, Control Signals, Memory & Registers

---

## 📂 Project Structure
RISC-V-CPU-Simulator/
├── sample_part1.txt # Sample instruction file (binary format)
├── sample_part2.txt # Second sample instruction set
├── cpu_simulator.cpp # Main source code
└── README.md # Documentation


---

## 🚀 How It Works
1. **Fetch**: Retrieves the instruction at the current PC.
2. **Decode**: Parses the instruction into opcode, registers, and immediate values.
3. **Control Unit**: Sets control signals (RegWrite, MemRead, etc.) based on opcode.
4. **Execute**: Performs ALU operations (e.g., ADD, SUB, comparisons for branches).
5. **Memory**: Reads/writes from/to simulated data memory.
6. **Writeback**: Updates the register file (if required).
7. **Clock Cycle Count**: Increments after each instruction cycle.

---
## 📋 How to use

Use g++ to compile
g++ cpu_simulator.cpp -o cpu_simulator

Run it:
./cpu_simulator

When prompted, enter either:

sample_part1.txt
sample_part2.txt
