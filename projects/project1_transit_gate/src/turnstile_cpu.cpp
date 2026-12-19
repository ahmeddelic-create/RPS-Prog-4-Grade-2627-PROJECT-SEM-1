#include "turnstile_cpu.h"

// ==============================================================================
// STUDENT ASSIGNMENT: Virtual Turnstile CPU Register Machine
// ==============================================================================
// Read each instruction carefully. Follow the CLUES and refer to the suggested
// lessons to implement each member function.
// ==============================================================================

// TODO 1: Load commuter balance into register AX.
// CLUE: Need help? Review Lesson 19 (Assembly Fundamentals: Registers & Instructions)
//       and Lesson 14 (Separating Declarations and Definitions).
void TurnstileCPU::MOV_AX(int balance) {
    AX = balance;
}

// TODO 2: Load base fare into register BX.
// CLUE: Review Lesson 19 (Assembly Fundamentals: Registers & Instructions).
void TurnstileCPU::MOV_BX(int baseFare) {
    BX = baseFare;
}

// TODO 3: Load ticket tier divisor factor into register CX (e.g., 1 for Standard, 2 for Student).
// CLUE: Review Lesson 19 (Assembly Fundamentals: Registers & Instructions).
void TurnstileCPU::MOV_CX(int divisor) {
    CX = divisor;
}

// TODO 4: Add value to register AX (Accumulator).
// CLUE: Review Lesson 19 (Assembly Fundamentals: Arithmetic Instructions).
void TurnstileCPU::ADD_AX(int val) {
    AX += val;
}

// TODO 5: Deduct value from register AX.
// CLUE: Review Lesson 19 (Assembly Fundamentals: Arithmetic Instructions).
void TurnstileCPU::SUB_AX(int val) {
    AX -= val;
}

// TODO 6: Calculate final fare into register DX.
// Formula: DX = BX / CX (Base fare divided by discount factor).
// Guard: If CX <= 0, set CX = 1 to prevent division by zero!
// CLUE: Review Lesson 04 (Compiler Optimization) & Lesson 19.
void TurnstileCPU::COMPUTE_FARE() {
    // Guard against division by zero / invalid discount divisor before computing fare.
    if (CX <= 0) {
        CX = 1;
    }
    DX = BX / CX;
}

// TODO 7: Deduct calculated fare (DX) from passenger balance (AX).
// Formula: AX = AX - DX.
// CLUE: Review Lesson 19.
void TurnstileCPU::SUB_BALANCE() {
    // Deduct final fare (DX) from card balance (AX) after gate approval.
    AX = AX - DX;
}

// TODO 8: Compare card balance (AX) with final fare (DX).
// Set ZeroFlag = true if AX == DX, otherwise false.
// Set SignFlag = true if AX < DX (insufficient balance!), otherwise false.
// CLUE: Review Lesson 19 (Assembly Fundamentals: Comparison & Status Flags).
void TurnstileCPU::CMP_BALANCE_FARE() {
    // Boundary trace (balance AX vs fare DX):
    // - Equal (AX == DX): ZeroFlag = true, SignFlag = false (exact fare, gate can open)
    // - Greater/sufficient (AX > DX): ZeroFlag = false, SignFlag = false
    // - Less/insufficient (AX < DX): ZeroFlag = false, SignFlag = true (avoids stale flags)
    ZeroFlag = (AX == DX);
    SignFlag = (AX < DX);
}

// TODO 9: Compare register AX with register BX.
// Set ZeroFlag = true if AX == BX, otherwise false.
// Set SignFlag = true if AX < BX, otherwise false.
// CLUE: Review Lesson 19 (Assembly Fundamentals: Comparison & Status Flags).
void TurnstileCPU::CMP_AX_BX() {
    // Boundary trace (AX vs BX):
    // - Equal (AX == BX): ZeroFlag = true, SignFlag = false
    // - Greater (AX > BX): ZeroFlag = false, SignFlag = false
    // - Less (AX < BX): ZeroFlag = false, SignFlag = true
    ZeroFlag = (AX == BX);
    SignFlag = (AX < BX);
}

// TODO 10: Jump if Greater or Equal (JGE) - Open Gate.
// If balance is sufficient (SignFlag is false / balance >= fare):
//   1. Set CX = 1 (Signal open)
//   2. Set GateReg = 1
//   3. Return true
// Otherwise return false.
// CLUE: Review Lesson 19 (Assembly Fundamentals: Conditional Branching).
bool TurnstileCPU::JGE_OPEN() {
    // Reads SignFlag set by CMP (not raw AX/DX): !SignFlag means balance >= fare.
    if (!SignFlag) {
        CX = 1;
        GateReg = 1;
        return true;
    }
    return false;
}

// TODO 11: Jump if Less (JL) - Deny Access.
// If balance is insufficient (SignFlag is true / balance < fare):
//   1. Set CX = 0 (Signal locked)
//   2. Set GateReg = 0
//   3. Return true
// Otherwise return false.
// CLUE: Review Lesson 19 (Assembly Fundamentals: Conditional Branching).
bool TurnstileCPU::JL_DENY() {
    // Reads SignFlag set by CMP: SignFlag == true means insufficient balance -> lock gate.
    if (SignFlag) {
        CX = 0;
        GateReg = 0;
        return true;
    }
    return false;
}
