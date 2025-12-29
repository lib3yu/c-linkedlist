# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

**When reviewing code, prioritize checking adherence to CRITICAL DESIGN PHILOSOPHY above all else.**

---

## ⚠️ CRITICAL DESIGN PHILOSOPHY ⚠️

**READ THIS BEFORE WRITING ANY CODE**

### 1. Don't Overthink Interfaces

Interfaces must be **simple, direct, intuitive**. Do not add unnecessary abstraction layers for "flexibility" or "extensibility." Callers need APIs that work directly, not design patterns to decode.

### 2. Don't Over-Defend

Over-defensive programming (excessive parameter validation, error handling branches) makes code harder to read and use. Trust callers to provide valid input, validate only when necessary.

**Principle**: Matching caller expectations is more important than "protecting" them.

### 3. Intuitive Expectations First

Function behavior must match the literal meaning of its name. No hesitation, no confirmations, no surprises.

### 4. Fact-Based Judgments

Judge based on actual use cases, not "might need later." Follow language idioms, don't import patterns from other languages. Performance and readability claims need actual evidence.

### 5. No People-Pleasing

Don't add unnecessary comments to "look professional." Don't over-document "for completeness." State facts, point out issues. No "sandwich method" (compliment-criticize-compliment).

### 6. Code as Doc

Code should be self-documenting. Names and structure should convey intent without requiring external explanation. If you need comments to explain what code does, the code is poorly written.

### 7. Explain Why, Not What

Necessary comments should explain **why**, not repeat **what** the code does.

---

## User Development Plan Implementation Standards

**WORKFLOW FOR HANDLING USER DEVELOPMENT REQUESTS**

### 1. Plan Assessment

When the user proposes a development plan:
- Fully assess the workload and complexity
- Provide feedback to the user about the plan's scope
- The plan remains in a "pending review" state awaiting user approval

### 2. Complexity Evaluation

If the development plan is too complex to complete in one session or would benefit from a multi-step approach:
- Inform the user of the recommendation to split into stages
- Explain the rationale for staged implementation
- Wait for user review and decision before proceeding

### 3. TODO Creation (After Approval)

Once the development plan is approved by the user:
- Create a complete development plan TODO list
- Each TODO item must be a **minimal completable unit**:
  - Can be independently explained
  - Can be independently tested
  - Not bloated (single responsibility)
- This structure facilitates user review and progress tracking

---

## Project Overview

This is a doubly-linked list implementation in C, transitioning from a generic template project. The implementation follows STM32 HAL coding conventions rigorously.

## Build Commands

```bash
make              # Build the project (outputs to build/demo)
make clean        # Remove the build/ directory
make show         # Display build variables (C_SOURCES, OBJECTS, CFLAGS, LDFLAGS)
./build/demo      # Run the compiled executable
```

## STM32 HAL Coding Style

**ALL source files must follow the STM32 HAL documentation format:**

```c
/**
  ******************************************************************************
  * File Name          : filename.c
  * Description        : Brief description
  ******************************************************************************
  * @attention
  *
  * Copyright (c) lib3yu(neon).
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
***/

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
/* Private includes ----------------------------------------------------------*/
/* Private define 0 ----------------------------------------------------------*/
/* Private macro 0 -----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private define 1 ----------------------------------------------------------*/
/* Private macro 1 -----------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private define 2 ----------------------------------------------------------*/
/* Private macro 2 -----------------------------------------------------------*/
/* Private function code -----------------------------------------------------*/
/* Public application code ---------------------------------------------------*/

#ifdef __cplusplus
}
#endif
```

Header files use these sections:
- `/* Public define 0 -----------------------------------------------------------*/`
- `/* Public macro ------------------------------------------------------------*/`
- `/* Public typedef ------------------------------------------------------------*/`
- `/* Public variables ----------------------------------------------------------*/`
- `/* Public function prototypes ------------------------------------------------*/`
- `/* Inline functions ----------------------------------------------------------*/`

## Linked List Architecture

**Core Structures** ([linkedlist.h:33-44](linkedlist.h#L33-L44)):
- `ListElement`: Doubly-linked node with `prev`, `next`, and `void *content`
- `List`: Container with `first`, `end` pointers, `count`, and `capacity`

**Design Patterns**:
- Generic storage via `void *content` - can hold any data type
- Callback-based comparison via `int(*callback)(const void*, const void*)`
- Built-in comparators: `intcompare()` and `strcompare()`
- Separation of "Remove" (free) vs "Detach" (don't free) vs "Pop" (return content)

**Naming Conventions**:
- Functions: `Pascal_Case` with `List_` prefix (e.g., `List_Append`, `List_Initialize`)
- Pointer params: Hungarian notation hint (e.g., `aList`, `newel`)

## Important Implementation Notes

1. **Update Makefile**: When implementing the linked list functions in [linkedlist.c](linkedlist.c), you must add `linkedlist.c` to `C_SOURCES` in the [Makefile:32-33](Makefile#L32-L33):

```makefile
C_SOURCES :=
C_SOURCES += main.c
C_SOURCES += linkedlist.c  # Add this line
```

2. **Current State**: The API in [linkedlist.h](linkedlist.h) is fully declared with 24 functions, but [linkedlist.c](linkedlist.c) contains only boilerplate - no implementations exist yet.

3. **Include Paths**: The Makefile expects headers in an `include/` directory (via `-Iinclude`), but currently headers are in the root. Adjust `C_INCLUDES` if adding an include directory.
