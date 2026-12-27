#include <stddef.h>
// Script VM of monolib_mm. The assertion strings of the game name its source
// `C:/Monolithsoft/BF2/prog/libs/monolib_mm/source/vm/yvm2.c`: it is a C file. VMData-like values of the stack hold
// 8-byte pointers at 4-byte aligned offsets (12-byte elements), so that type is packed.
//
// Layout evidence: the pool getters (vmIdPoolGet 0x7100786c74 ...), vmThreadCreate 0x71007873b0, vmPush 0x7100787e2c
// and the opcode table at 0x71011b05a0 (96 entries, the strings of the table name every VMC_ opcode).
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "types.h"
#include "vm/vm.h"
#include "vm/vm_plugin.h"

#line 1 "C:/Monolithsoft/BF2/prog/libs/monolib_mm/source/vm/yvm2.c"

// sSbHeader of the original: header of a script binary, the magic is "SB  ".
struct sSbHeader {
  char unknown00[4]; // Inferred role: magic "SB  "; original member name unknown.
  u8 unknown04;      // Inferred role: version, at least 2; original member name unknown.
  u8 unknown05;      // Inferred role: unused; original member name unknown.
  u8 unknown06;      // Inferred role: flags, bit 1 asks for the scrambled code; original member name unknown.
  u8 unknown07;      // Inferred role: flags, bit 0 is set once linked; original member name unknown.
  int codeOfs;       // offset of the code block, named by the assertion text of vmCodeExecSub
  int unknown0c;     // Inferred role: offset of the id pool; original member name unknown.
  int unknown10;     // Inferred role: offset of the int pool; original member name unknown.
  int unknown14;     // Inferred role: offset of the fixed pool; original member name unknown.
  int unknown18;     // Inferred role: offset of the string pool; original member name unknown.
  int unknown1c;     // Inferred role: offset of the function pool; original member name unknown.
  int unknown20;     // Inferred role: offset of the plugin pool; original member name unknown.
  int unknown24;     // Inferred role: offset of the object class pool; original member name unknown.
  int unknown28;     // Inferred role: offset of the far function pool; original member name unknown.
  int unknown2c;     // Inferred role: offset of the static data pool; original member name unknown.
  int unknown30;     // Inferred role: offset of the local pool; original member name unknown.
  u32 unknown34;     // Inferred role: offset of the system attribute pool; original member name unknown.
  int unknown38;     // Inferred role: offset of the user attribute pool; original member name unknown.
};

// Inferred role: header of a pool of a script binary (data offset, entry count, entry size); original name unknown.
struct unknown001 {
  int unknown00; // Inferred role: offset of the entries from the pool; original member name unknown.
  int num;       // member named by the assertion texts ("pId->num > no")
  int unknown08; // Inferred role: entry size; original member name unknown.
};

// Inferred role: header of the local pool of a script binary, whose counts are unsigned; original name unknown.
struct unknown002 {
  u32 unknown00; // Inferred role: offset of the entries from the pool; original member name unknown.
  u32 num;       // member named by the assertion text ("(s32)pLocal->num > no")
  int unknown08; // Inferred role: entry size; original member name unknown.
};

// Inferred role: entry of the function pool of a script binary; original name unknown.
struct unknown003 {
  u16 unknown00; // Inferred role: id of the name; original member name unknown.
  u16 unknown02; // Inferred role: number of arguments; original member name unknown.
  u16 unknown04; // Inferred role: minimum number of arguments; original member name unknown.
  u16 unknown06; // Inferred role: unused here; original member name unknown.
  u16 unknown08; // Inferred role: local pool index, 0xffff for none; original member name unknown.
  u16 unknown0a; // Inferred role: unused here; original member name unknown.
  int unknown0c; // Inferred role: entry address of the code; original member name unknown.
  int unknown10; // Inferred role: unused here; original member name unknown.
};

// Inferred role: header of the static data pool and of an entry of the local pool of a script binary (u32 offset of the
// values, signed count; vmLink reads the count with a signed compare); original name unknown.
struct unknown023 {
  u32 unknown00; // Inferred role: offset of the values from the header; original member name unknown.
  int num;       // Inferred role: number of values; original member name unknown.
};

// Inferred role: entry of the plugin and far function pools of a script binary (package or plugin index, function index);
// original name unknown.
struct unknown022 {
  u16 unknown00; // Inferred role: package or plugin index; original member name unknown.
  u16 unknown02; // Inferred role: function index; original member name unknown.
};

// sSbCode of the original: header of the code block of a script binary.
struct sSbCode {
  int unknown00; // Inferred role: offset of the code from the block; original member name unknown.
  int unknown04; // Inferred role: function index run by vmStart; original member name unknown.
  int max;       // member named by the assertion text of the return instruction
};

// The game stores 8-byte pointers at 4-byte aligned offsets in the 12-byte stack value (ldur x0, [x1, #4]), so the type
// is packed to 4 or less. Decision 2026-11-14 #15: pack(1). The game's loads exclude 4: vmArgFunctionGet and vmOCNameGet
// test the type byte, call the error function and then read the halfword at offset 2 with a separate load (`ldrb w8, [x19]`
// at 0x7100787aa8, `ldrh w8, [x19, #2]` at 0x7100787ab8; 0x7100787d78 and 0x7100787d9c), whereas with pack(4) clang 3.9 knows
// the byte is 4-aligned and widens its load to 32 bits (17 and 26 instructions instead of 14 and 23). pack(2) matches too
// (78 of 78 functions of the file match with 4, 2 and 1 alike); size and offsets are the same, only the alignment differs,
// and nothing in the game separates 2 from 1.
#pragma pack(push, 1)

// Inferred role: value of the VM stack (a VMData of the original is the 4-byte operand read by vmDataGet); original
// name unknown.
struct unknown004 {
  union {
    // A tagged record: the generic variant first, for the types whose bytes 1 to 3 hold nothing (nil, booleans, numbers), then
    // the variant with a halfword at offset 2 (never byte 1): string length (strh at 0x710078abf4), array size (ldrh at
    // 0x7100787b1c), function and plugin package (ldrh at 0x7100787ab8, strh at 0x7100786fc8), class of an object (ldrh at
    // 0x7100787d9c), count of a call frame (sturh at 0x71007886c8). The order matters: with the three bytes declared as such,
    // the never written bytes of `data` in vmCodeExecSub get a slot of alignment 4 (frame of 160); with a {u8, u16} pair
    // there the slot has alignment 8 (frame of 176).
    struct {
      u8 unknown00; // Inferred role: type; original member name unknown.
      u8 unknown01[3];
      union {
        struct {
          s32 unknown04; // Inferred role: integer value; original member name unknown.
          s32 unknown08; // Inferred role: unused here; original member name unknown.
        };
        f32 unknown04_1;         // Inferred role: fixed value; original member name unknown.
        const char *unknown04_2; // Inferred role: string value; original member name unknown.
        void *unknown04_4;       // Inferred role: object; original member name unknown.
      };
    };
    struct {
      u8 _00[0x02 - 0x00];
      u16 unknown02; // Inferred role: length, array size, package or class by type; original member name unknown.
    };
  };
};

#pragma pack(pop)

// VMData of the original: the operand read from the code by vmDataGet (its assertion text compares with sizeof).
typedef u32 VMData;

// Inferred role: registers of a VM thread; original name unknown ("reg" is named by the assertion texts).
struct unknown006 {
  int pc;        // program counter, named by the assertion texts
  int sp;        // stack pointer, named by the assertion texts
  int unknown08; // Inferred role: base pointer; original member name unknown.
};

// Inferred role: thread of the script VM (pThread of the assertion texts); original type name unknown.
struct unknown007 {
  unknown006 reg;
  int unknown0c;         // Inferred role: exception kind; original member name unknown.
  int unknown10;         // Inferred role: pc of the exception; original member name unknown.
  unknown004 unknown14;  // Inferred role: first value of the exception; original member name unknown.
  unknown004 unknown20;  // Inferred role: second value of the exception; original member name unknown.
  s16 unknown2c;         // Inferred role: package index; original member name unknown.
  int unknown30;         // Inferred role: function index; original member name unknown.
  s16 unknown34;         // Inferred role: package index; original member name unknown.
  sSbHeader *pSb;        // script binary, named by the assertion texts
  const u8 *unknown40;   // Inferred role: code; original member name unknown.
  unknown004 *unknown48; // Inferred role: static data; original member name unknown.
  unknown004 *unknown50; // Inferred role: stack; original member name unknown.
  int stackSize;         // named by the assertion texts
  int unknown5c;         // Inferred role: thread id; original member name unknown.
  u32 unknown60;         // Inferred role: state, bit 31 set when asleep; original member name unknown.
  u16 unknown64;         // Inferred role: wait mode; original member name unknown.
  s16 unknown66;         // Inferred role: work index; original member name unknown.
  void *unknown68[3];    // Inferred role: work slots; original member name unknown.
  s16 unknown80;         // Inferred role: number of unreturned calls; original member name unknown.
};

// Inferred role: slot of the package table; original name unknown.
struct unknown008 {
  sSbHeader *unknown00;  // Inferred role: script binary of the package; original member name unknown.
  const char *unknown08; // Inferred role: name of the package; original member name unknown.
};

// Inferred role: slot of the plugin table; original name unknown.
struct unknown010 {
  const char *unknown00; // Inferred role: name of the plugin; original member name unknown.
  unknown009 *unknown08; // Inferred role: functions of the plugin; original member name unknown.
};

// Inferred role: state of the script VM, cleared by vmInit and vmDestory; original name unknown.
struct unknown014 {
  unknown008 unknown00[32];         // Inferred role: package table; original member name unknown.
  unknown007 *unknown200;           // Inferred role: running thread; original member name unknown.
  int unknown208;                   // Inferred role: id of the next thread; original member name unknown.
  unknown007 *unknown210[32];       // Inferred role: threads to run this frame; original member name unknown.
  unknown007 unknown310[32];        // Inferred role: threads; original member name unknown.
  unknown004 unknown1410[32][0x80]; // Inferred role: stack of each thread; original member name unknown.
  unknown010 unknownd410[0x30];     // Inferred role: plugin table; original member name unknown.
  unknown013 *unknownd710[0x30];    // Inferred role: object class table; original member name unknown.
  unknown013 *unknownd890;          // Inferred role: builtin object class; original member name unknown.
};

static_assert(sizeof(unknown004) == 0xc, "stack value size");
static_assert(offsetof(unknown004, unknown04) == 4, "stack value");
static_assert(sizeof(unknown003) == 0x14, "function pool entry size");
static_assert(offsetof(unknown003, unknown0c) == 0xc, "function pool entry");
static_assert(sizeof(sSbHeader) == 0x3c, "script binary header size");
static_assert(offsetof(sSbHeader, unknown38) == 0x38, "script binary header");
static_assert(sizeof(unknown001) == 0xc, "pool header size");
static_assert(sizeof(unknown002) == 0xc, "local pool header size");
static_assert(sizeof(sSbCode) == 0xc, "code header size");
static_assert(offsetof(unknown007, pSb) == 0x38, "thread");
static_assert(offsetof(unknown007, unknown40) == 0x40, "thread");
static_assert(offsetof(unknown007, unknown50) == 0x50, "thread");
static_assert(offsetof(unknown007, stackSize) == 0x58, "thread");
static_assert(sizeof(unknown007) == 0x88, "thread size");
static_assert(offsetof(unknown014, unknown200) == 0x200, "VM state");
static_assert(offsetof(unknown014, unknown310) == 0x310, "VM state");
static_assert(offsetof(unknown014, unknown1410) == 0x1410, "VM state");
static_assert(offsetof(unknown014, unknownd410) == 0xd410, "VM state");
static_assert(offsetof(unknown014, unknownd710) == 0xd710, "VM state");
static_assert(offsetof(unknown014, unknownd890) == 0xd890, "VM state");
static_assert(sizeof(unknown014) == 0xd898, "VM state size");

// Inferred role: the state of the script VM; original name unknown.
static unknown014 unknown017;

// Inferred macro name; macros leave no trace in the binary.
#define VM_OFFSET(type, base, offset) reinterpret_cast<type *>(reinterpret_cast<char *>(base) + (offset))

// Inferred macro name; macros leave no trace in the binary. The original is a C file: its assertion texts show NULL
// expanded to ((void*)0), which a C++ file cannot spell through the assert macro.
#define VM_ASSERT_TEXT(condition, text) ((condition) || (__assert_fail(text, __FILE__, __LINE__, __func__), 0))

// Object types of the script VM. `OT_SYS` is named by the assertion text `type < OT_SYS` of vmCodeExecSub; the other
// names are derived from the type name table of getScTypeName (0x71011b0a20): `OT_` plus the string in upper case.
enum {
  OT_NIL = 0,
  OT_TRUE = 1,
  OT_FALSE = 2,
  OT_INT = 3,
  OT_FIXED = 4,
  OT_STRING = 5,
  OT_ARRAY = 6,
  OT_FUNCTION = 7,
  OT_PLUGIN = 8,
  OT_OC = 9,
  OT_SYS = 10,
};

// Opcodes of the script VM, named after the strings of the opcode table at 0x71011b05a0 (`VMC_` plus the string, the
// prefix being the one of the assertion text `code < VMC_MAX`). VMC_MAX is the number of entries of the table.
enum {
  VMC_NOP = 0x00,
  VMC_CONST_0 = 0x01,
  VMC_CONST_1 = 0x02,
  VMC_CONST_2 = 0x03,
  VMC_CONST_3 = 0x04,
  VMC_CONST_4 = 0x05,
  VMC_CONST_I = 0x06,
  VMC_CONST_I_W = 0x07,
  VMC_POOL_INT = 0x08,
  VMC_POOL_INT_W = 0x09,
  VMC_POOL_FIXED = 0x0a,
  VMC_POOL_FIXED_W = 0x0b,
  VMC_POOL_STR = 0x0c,
  VMC_POOL_STR_W = 0x0d,
  VMC_LD = 0x0e,
  VMC_ST = 0x0f,
  VMC_LD_ARG = 0x10,
  VMC_ST_ARG = 0x11,
  VMC_ST_ARG_OMIT = 0x12,
  VMC_LD_0 = 0x13,
  VMC_LD_1 = 0x14,
  VMC_LD_2 = 0x15,
  VMC_LD_3 = 0x16,
  VMC_ST_0 = 0x17,
  VMC_ST_1 = 0x18,
  VMC_ST_2 = 0x19,
  VMC_ST_3 = 0x1a,
  VMC_LD_ARG_0 = 0x1b,
  VMC_LD_ARG_1 = 0x1c,
  VMC_LD_ARG_2 = 0x1d,
  VMC_LD_ARG_3 = 0x1e,
  VMC_ST_ARG_0 = 0x1f,
  VMC_ST_ARG_1 = 0x20,
  VMC_ST_ARG_2 = 0x21,
  VMC_ST_ARG_3 = 0x22,
  VMC_LD_STATIC = 0x23,
  VMC_LD_STATIC_W = 0x24,
  VMC_ST_STATIC = 0x25,
  VMC_ST_STATIC_W = 0x26,
  VMC_LD_AR = 0x27,
  VMC_ST_AR = 0x28,
  VMC_LD_NIL = 0x29,
  VMC_LD_TRUE = 0x2a,
  VMC_LD_FALSE = 0x2b,
  VMC_LD_FUNC = 0x2c,
  VMC_LD_FUNC_W = 0x2d,
  VMC_LD_PLUGIN = 0x2e,
  VMC_LD_PLUGIN_W = 0x2f,
  VMC_LD_FUNC_FAR = 0x30,
  VMC_LD_FUNC_FAR_W = 0x31,
  VMC_MINUS = 0x32,
  VMC_NOT = 0x33,
  VMC_L_NOT = 0x34,
  VMC_ADD = 0x35,
  VMC_SUB = 0x36,
  VMC_MUL = 0x37,
  VMC_DIV = 0x38,
  VMC_MOD = 0x39,
  VMC_OR = 0x3a,
  VMC_AND = 0x3b,
  VMC_R_SHIFT = 0x3c,
  VMC_L_SHIFT = 0x3d,
  VMC_EQ = 0x3e,
  VMC_NE = 0x3f,
  VMC_GT = 0x40,
  VMC_LT = 0x41,
  VMC_GE = 0x42,
  VMC_LE = 0x43,
  VMC_L_OR = 0x44,
  VMC_L_AND = 0x45,
  VMC_JMP = 0x46,
  VMC_JPF = 0x47,
  VMC_CALL = 0x48,
  VMC_CALL_W = 0x49,
  VMC_CALL_IND = 0x4a,
  VMC_RET = 0x4b,
  VMC_NEXT = 0x4c,
  VMC_PLUGIN = 0x4d,
  VMC_PLUGIN_W = 0x4e,
  VMC_CALL_FAR = 0x4f,
  VMC_CALL_FAR_W = 0x50,
  VMC_GET_OC = 0x51,
  VMC_GET_OC_W = 0x52,
  VMC_GETTER = 0x53,
  VMC_GETTER_W = 0x54,
  VMC_SETTER = 0x55,
  VMC_SETTER_W = 0x56,
  VMC_SEND = 0x57,
  VMC_SEND_W = 0x58,
  VMC_TYPEOF = 0x59,
  VMC_SIZEOF = 0x5a,
  VMC_SWITCH = 0x5b,
  VMC_INC = 0x5c,
  VMC_DEC = 0x5d,
  VMC_EXIT = 0x5e,
  VMC_BP = 0x5f,
  VMC_MAX = 0x60,
};

#pragma pack(push, 4)

// Inferred role: entry of the opcode table, 12 bytes (the 8-byte pointer sits at a 4-byte aligned offset, so the type is
// packed to 4); original name unknown.
struct unknown019 {
  const char *unknown00; // Inferred role: name of the opcode; original member name unknown.
  s16 unknown08;         // Inferred role: size of the operand in bytes; original member name unknown.
  s16 unknown0a;         // Inferred role: change of the stack pointer; original member name unknown.
};

#pragma pack(pop)

static_assert(sizeof(unknown019) == 0xc, "opcode table entry size");

// Inferred role: opcode table, indexed by opcode (0x71011b05a0); original name unknown.
static const unknown019 unknown020[VMC_MAX] = {
    {"NOP", 0, 0},         {"CONST_0", 0, 1},       {"CONST_1", 0, 1},      {"CONST_2", 0, 1},      {"CONST_3", 0, 1},     {"CONST_4", 0, 1},    {"CONST_I", 1, 1},      {"CONST_I_W", 2, 1},
    {"POOL_INT", 1, 1},    {"POOL_INT_W", 2, 1},    {"POOL_FIXED", 1, 1},   {"POOL_FIXED_W", 2, 1}, {"POOL_STR", 1, 1},    {"POOL_STR_W", 2, 1}, {"LD", 1, 1},           {"ST", 1, -1},
    {"LD_ARG", 1, 1},      {"ST_ARG", 1, -1},       {"ST_ARG_OMIT", 1, -1}, {"LD_0", 0, 1},         {"LD_1", 0, 1},        {"LD_2", 0, 1},       {"LD_3", 0, 1},         {"ST_0", 0, -1},
    {"ST_1", 0, -1},       {"ST_2", 0, -1},         {"ST_3", 0, -1},        {"LD_ARG_0", 0, 1},     {"LD_ARG_1", 0, 1},    {"LD_ARG_2", 0, 1},   {"LD_ARG_3", 0, 1},     {"ST_ARG_0", 0, -1},
    {"ST_ARG_1", 0, -1},   {"ST_ARG_2", 0, -1},     {"ST_ARG_3", 0, -1},    {"LD_STATIC", 1, 1},    {"LD_STATIC_W", 2, 1}, {"ST_STATIC", 1, -1}, {"ST_STATIC_W", 2, -1}, {"LD_AR", 0, -1},
    {"ST_AR", 0, -3},      {"LD_NIL", 0, 1},        {"LD_TRUE", 0, 1},      {"LD_FALSE", 0, 1},     {"LD_FUNC", 1, 1},     {"LD_FUNC_W", 2, 1},  {"LD_PLUGIN", 1, 1},    {"LD_PLUGIN_W", 2, 1},
    {"LD_FUNC_FAR", 1, 1}, {"LD_FUNC_FAR_W", 2, 1}, {"MINUS", 0, 0},        {"NOT", 0, -1},         {"L_NOT", 0, -1},      {"ADD", 0, -1},       {"SUB", 0, -1},         {"MUL", 0, -1},
    {"DIV", 0, -1},        {"MOD", 0, -1},          {"OR", 0, -1},          {"AND", 0, -1},         {"R_SHIFT", 0, -1},    {"L_SHIFT", 0, -1},   {"EQ", 0, -1},          {"NE", 0, -1},
    {"GT", 0, -1},         {"LT", 0, -1},           {"GE", 0, -1},          {"LE", 0, -1},          {"L_OR", 0, -1},       {"L_AND", 0, -1},     {"JMP", 2, 0},          {"JPF", 2, -1},
    {"CALL", 1, 0},        {"CALL_W", 2, 0},        {"CALL_IND", 0, 0},     {"RET", 0, 0},          {"NEXT", 0, 0},        {"PLUGIN", 1, 0},     {"PLUGIN_W", 2, 0},     {"CALL_FAR", 1, 0},
    {"CALL_FAR_W", 2, 0},  {"GET_OC", 1, 0},        {"GET_OC_W", 2, 0},     {"GETTER", 1, 0},       {"GETTER_W", 2, 0},    {"SETTER", 1, -1},    {"SETTER_W", 2, -1},    {"SEND", 1, 0},
    {"SEND_W", 2, 0},      {"TYPEOF", 0, 0},        {"SIZEOF", 0, 0},       {"SWITCH", 1, 0},       {"INC", 0, 0},         {"DEC", 0, 0},        {"EXIT", 0, 0},         {"BP", 0, 0},
};

static_assert(sizeof(unknown020) == VMC_MAX * 0xc, "opcode table size");

extern "C" {

int vmCodeExecSub(unknown007 *pThread);

int vmPluginModuleSearch(const char *mName);
void vmHalt();

#line 401
int vmPluginRegist(const char *mName, unknown009 *pPlugin) {
  VM_ASSERT_TEXT(mName != 0 && pPlugin != 0, "mName != ((void*)0) && pPlugin != ((void*)0)");
  if (vmPluginModuleSearch(mName)) {
    return 1;
  }
  for (int i = 0; i < 0x30; i++) {
    if (unknown017.unknownd410[i].unknown00 == 0) {
      unknown017.unknownd410[i].unknown00 = mName;
      unknown017.unknownd410[i].unknown08 = pPlugin;
      return 1;
    }
  }
  return 0;
}

#line 597
void **vmWkGet(unknown007 *pThread, int idx) {
  assert(idx >= 0 && idx < 3);
  return &pThread->unknown68[idx];
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the scramble of encodeScrambleSub over size bytes, each word taken apart with shifts. User: unknown035, inlined in encodeScramble (1.0.0: 0x7100786b80). Forms tried without it
// (measured): encodeScrambleSub inlined, and this loop written in unknown035 (73 to 87 instructions against 61).
static void scrambleWords(u32 *pWord, int size) {
  for (int i = 0; i < size; i += 4, pWord++) {
    u8 b[4];
    for (int k = 0; k < 4; k++) {
      b[k] = reinterpret_cast<u8 *>(pWord)[k];
    }
    u32 word;
    memcpy(&word, b, 4);
    b[0] = ((word >> 2) & 0x3f) | ((word >> 18) & 0xc0);
    b[1] = ((word >> 10) & 0x3f) | ((word << 6) & 0xc0);
    b[2] = ((word >> 18) & 0x3f) | ((word >> 2) & 0xc0);
    b[3] = ((word >> 26) & 0x3f) | ((word >> 10) & 0xc0);
    memcpy(pWord, b, 4);
  }
}

// Inferred role: scrambles the strings of a pool, from the end of its entries to endOffset; original name unknown.
static void unknown035(sSbHeader *pSb, int poolOffset, int endOffset) {
  unknown001 *pPool = VM_OFFSET(unknown001, pSb, poolOffset);
  char *entries = VM_OFFSET(char, pPool, pPool->unknown00);
  u32 *pWord = reinterpret_cast<u32 *>(entries + pPool->num * pPool->unknown08);
  int size = VM_OFFSET(char, pSb, endOffset) - reinterpret_cast<char *>(pWord);
  scrambleWords(pWord, size / 4 * 4);
}

void encodeScramble(sSbHeader *pSb) {
  unknown035(pSb, pSb->unknown0c, pSb->unknown10);
  unknown035(pSb, pSb->unknown18, pSb->unknown1c);
}

#line 1493
char *vmIdPoolGet(sSbHeader *pSb, int no) {
  unknown001 *pId = VM_OFFSET(unknown001, pSb, pSb->unknown0c);
  assert(pId->num > no);
  char *entries = VM_OFFSET(char, pId, pId->unknown00);
  int offset;
  if (pId->unknown08 == 2) {
    offset = *reinterpret_cast<u16 *>(entries + pId->unknown08 * no);
  } else {
    offset = *reinterpret_cast<int *>(entries + pId->unknown08 * no);
  }
  return entries + offset;
}

#line 1509
int vmIntPoolGet(sSbHeader *pSb, int no) {
  unknown001 *pInt = VM_OFFSET(unknown001, pSb, pSb->unknown10);
  assert(pInt->num > no);
  int *entries = VM_OFFSET(int, pInt, pInt->unknown00);
  return entries[no];
}

#line 1519
f32 vmFixedPoolGet(sSbHeader *pSb, int no) {
  unknown001 *pFixed = VM_OFFSET(unknown001, pSb, pSb->unknown14);
  assert(pFixed->num > no);
  f32 *entries = VM_OFFSET(f32, pFixed, pFixed->unknown00);
  return entries[no];
}

#line 1531
char *vmStringPoolGet(sSbHeader *pSb, int no) {
  unknown001 *pStr = VM_OFFSET(unknown001, pSb, pSb->unknown18);
  assert(pStr->num > no);
  char *entries = VM_OFFSET(char, pStr, pStr->unknown00);
  int offset;
  if (pStr->unknown08 == 2) {
    offset = *reinterpret_cast<u16 *>(entries + pStr->unknown08 * no);
  } else {
    offset = *reinterpret_cast<int *>(entries + pStr->unknown08 * no);
  }
  return entries + offset;
}

#line 1547
unknown003 *vmFunctionPoolGet(sSbHeader *pSb, int no) {
  unknown001 *pFunc = VM_OFFSET(unknown001, pSb, pSb->unknown1c);
  assert(pFunc->num > no);
  unknown003 *entries = VM_OFFSET(unknown003, pFunc, pFunc->unknown00);
  return &entries[no];
}

#line 1559
char *vmLocalPoolGet(sSbHeader *pSb, int no) {
  unknown002 *pLocal = VM_OFFSET(unknown002, pSb, pSb->unknown30);
  assert((s32)pLocal->num > no);
  char *entries = VM_OFFSET(char, pLocal, pLocal->unknown00);
  int offset;
  if (pLocal->unknown08 == 2) {
    offset = *reinterpret_cast<u16 *>(entries + pLocal->unknown08 * no);
  } else {
    offset = *reinterpret_cast<int *>(entries + pLocal->unknown08 * no);
  }
  return entries + offset;
}

#line 1576
char *vmSysAtrPoolGet(sSbHeader *pSb, int no) {
  unknown001 *pAtr = VM_OFFSET(unknown001, pSb, pSb->unknown34);
  assert(pAtr->num > no);
  return VM_OFFSET(char, pAtr, pAtr->unknown00) + pAtr->unknown08 * no;
}

#line 1588
char *vmUsrAtrPoolGet(sSbHeader *pSb, int no) {
  unknown001 *pAtr = VM_OFFSET(unknown001, pSb, pSb->unknown38);
  assert(pAtr->num > no);
  return VM_OFFSET(char, pAtr, pAtr->unknown00) + pAtr->unknown08 * no;
}

#line 1702
void vmPush(unknown007 *pThread, unknown004 *pData) {
  assert(pThread->reg.sp < pThread->stackSize);
  pThread->unknown50[pThread->reg.sp++] = *pData;
}

#line 1716
unknown004 *vmStackNextGet(unknown007 *pThread) {
  assert(pThread->reg.sp < pThread->stackSize);
  return &pThread->unknown50[pThread->reg.sp++];
}

#line 1729
unknown004 *vmStackPrevGet(unknown007 *pThread) {
  assert(pThread->reg.sp > 0);
  return &pThread->unknown50[--pThread->reg.sp];
}

void vmWaitModeSet(unknown007 *pThread) { pThread->unknown64 = 1; }

int vmWkIdxGet(unknown007 *pThread) { return pThread->unknown66; }

void vmWkIdxSet(unknown007 *pThread, s16 idx) { pThread->unknown66 = idx; }

void vmRetValSet(unknown007 *pThread, unknown004 *pData) {
  if (pThread->unknown64 == 0) {
    vmPush(pThread, pData);
  }
}

unknown004 *vmOCPropertyGet(unknown007 *pThread) { return &pThread->unknown50[pThread->reg.sp - 1]; }

int vmArgCntGet(unknown007 *pThread) { return pThread->unknown50[pThread->reg.sp - 1].unknown04 & 0xff; }

int vmCodeExec(unknown007 *pThread) { return vmCodeExecSub(pThread); }

void vmCodePut() {}

void vmPackageDump() {}

void vmStackDump() {}

void vmThreadDump() {}

void vmInit() { memset(&unknown017, 0, sizeof(unknown017)); }

void vmDestory() { memset(&unknown017, 0, sizeof(unknown017)); }

// Prototypes of functions defined further down (the original C file has them in its header).
int vmSbChk(const char *pSb);
unknown008 *vmPackageSearch(sSbHeader *pSb);
int vmPackageRegist(sSbHeader *pSb);
int vmPluginSearch(const char *mName, const char *fName);
int vmOCSearch(const char *name);
char *vmSysAtrSearch(sSbHeader *pSb, int no);
int vmFuncFarSearch(const char *mName, const char *fName);
void vmInitDataLink(sSbHeader *pSb, unknown004 *pData);
void encodeScramble(sSbHeader *pSb);

// The local pool loop reads the pool header and the entry of the pool by hand instead of calling vmLocalPoolGet: the game
// has no vmLocalPoolGet assertion (yvm2.c:1561) in this loop; the call form gives 389 instructions against the game's 378
// (measured), the loop written as a while loop with the entry read by hand gives 378 and matches.
#line 135
int vmLink(void *vm) {
  sSbHeader *pSb = static_cast<sSbHeader *>(vm);
  if (!vmSbChk(static_cast<const char *>(vm))) {
    vmMlAssert("[VM] INFINITY_LOOP", __FILE__, __LINE__);
  }
  if (!vmPackageRegist(pSb)) {
    return 0;
  }
  if (pSb->unknown07 & 1) {
    return 1;
  }
  pSb->unknown07 |= 1;
  if (pSb->unknown06 & 1) {
    vmHalt();
    return 0;
  }
  if (pSb->unknown06 & 2) {
    encodeScramble(pSb);
  }
  unknown001 *pPlugin = VM_OFFSET(unknown001, pSb, pSb->unknown20);
  unknown022 *pPluginEntries = VM_OFFSET(unknown022, pPlugin, pPlugin->unknown00);
  for (int i = 0; i < VM_OFFSET(unknown001, pSb, pSb->unknown20)->num; i++) {
    int result = vmPluginSearch(vmIdPoolGet(pSb, pPluginEntries[i].unknown00), vmIdPoolGet(pSb, pPluginEntries[i].unknown02));
    if (result == -1) {
      return 0;
    }
    pPluginEntries[i].unknown00 = result >> 16;
    pPluginEntries[i].unknown02 = result;
  }
  unknown001 *pOC = VM_OFFSET(unknown001, pSb, pSb->unknown24);
  u16 *pOCEntries = VM_OFFSET(u16, pOC, pOC->unknown00);
  for (int i = 0; i < VM_OFFSET(unknown001, pSb, pSb->unknown24)->num; i++) {
    int result = vmOCSearch(vmIdPoolGet(pSb, pOCEntries[i]));
    if (result == -1) {
      return 0;
    }
    pOCEntries[i] = result;
  }
  unknown001 *pFar = VM_OFFSET(unknown001, pSb, pSb->unknown28);
  unknown022 *pFarEntries = VM_OFFSET(unknown022, pFar, pFar->unknown00);
  for (int i = 0; i < VM_OFFSET(unknown001, pSb, pSb->unknown28)->num; i++) {
    int result = vmFuncFarSearch(vmIdPoolGet(pSb, pFarEntries[i].unknown00), vmIdPoolGet(pSb, pFarEntries[i].unknown02));
    if (result == -1) {
      return 0;
    }
    pFarEntries[i].unknown00 = result >> 16;
    pFarEntries[i].unknown02 = result;
  }
  unknown023 *pStatic = VM_OFFSET(unknown023, pSb, pSb->unknown2c);
  unknown004 *pStaticData = VM_OFFSET(unknown004, pStatic, pStatic->unknown00);
  for (int i = 0; i < VM_OFFSET(unknown023, pSb, pSb->unknown2c)->num; i++) {
    vmInitDataLink(pSb, pStaticData);
    pStaticData++;
  }
  int i = 0;
  while (i < static_cast<int>(VM_OFFSET(unknown002, pSb, pSb->unknown30)->num)) {
    unknown002 *pLocalPool = VM_OFFSET(unknown002, pSb, pSb->unknown30);
    char *pEntries = VM_OFFSET(char, pLocalPool, pLocalPool->unknown00);
    int offset = pLocalPool->unknown08 == 2 ? *reinterpret_cast<u16 *>(pEntries + pLocalPool->unknown08 * i) : *reinterpret_cast<int *>(pEntries + pLocalPool->unknown08 * i);
    unknown023 *pLocal = reinterpret_cast<unknown023 *>(pEntries + offset);
    unknown004 *pLocalData = VM_OFFSET(unknown004, pLocal, pLocal->unknown00);
    for (int j = 0; j < pLocal->num; j++) {
      vmInitDataLink(pSb, pLocalData);
      pLocalData++;
    }
    i++;
  }
  vmPackageSearch(pSb)->unknown08 = vmSysAtrSearch(pSb, 1);
  return 1;
}

u8 vmDataGet1(unknown007 *pThread, int pc) { return pThread->unknown40[pc]; }

u16 vmDataGet2(unknown007 *pThread, int pc) { return (pThread->unknown40[pc] << 8) | pThread->unknown40[pc + 1]; }

u32 vmDataGet4(unknown007 *pThread, int pc) { return (pThread->unknown40[pc] << 24) | (pThread->unknown40[pc + 1] << 16) | (pThread->unknown40[pc + 2] << 8) | pThread->unknown40[pc + 3]; }

VMData vmDataGet(unknown007 *pThread, int pc, u32 size) {
  switch (size) {
  case 1:
    return vmDataGet1(pThread, pc);
  case 2:
    return vmDataGet2(pThread, pc);
  case 4:
    return vmDataGet4(pThread, pc);
  default:
#line 1678
    assert(size <= sizeof(VMData));
    return 0;
  }
}

// Inferred role: type names indexed by script object type; no game symbol, original name unknown.
static const char *const unknown018[] = {"nil", "true", "false", "int", "fixed", "string", "array", "function", "plugin", "OC", "sys"};

const char *getScTypeName(int type) {
  if (static_cast<unsigned int>(type) > 10) {
    return "invalid";
  }
  return unknown018[type];
}

void vmHalt() {
#line 4066
  vmMlAssert("[VM] INFINITY_LOOP", __FILE__, __LINE__);
}

int vmSbChk(const char *pSb) {
  if (pSb == 0) {
    return 0;
  }
  if (pSb[0] != 'S') {
    return 0;
  }
  if (pSb[1] != 'B') {
    return 0;
  }
  if (pSb[2] != ' ') {
    return 0;
  }
  if (pSb[3] != ' ') {
    return 0;
  }
  return static_cast<u8>(pSb[4]) > 1;
}

// Inferred role: finds a package of the package table by its script binary; original name unknown.
unknown008 *vmPackageSearch(sSbHeader *pSb) {
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown00[i].unknown00 == pSb) {
      return &unknown017.unknown00[i];
    }
  }
  return 0;
}

int vmPackageSearchIdx(sSbHeader *pSb) {
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown00[i].unknown00 == pSb) {
      return i;
    }
  }
  return -1;
}

int vmPackageRegist(sSbHeader *pSb) {
  if (vmPackageSearch(pSb) != 0) {
    return 1;
  }
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown00[i].unknown00 == 0) {
      unknown017.unknown00[i].unknown00 = pSb;
      return 1;
    }
  }
  return 0;
}

int vmPluginModuleSearch(const char *mName) {
  for (int i = 0; i < 0x30; i++) {
    if (unknown017.unknownd410[i].unknown00 != 0 && strcmp(unknown017.unknownd410[i].unknown00, mName) == 0) {
      return 1;
    }
  }
  return 0;
}

int vmPluginSearch(const char *mName, const char *fName) {
  for (int i = 0; i < 0x30; i++) {
    if (unknown017.unknownd410[i].unknown00 != 0 && strcmp(unknown017.unknownd410[i].unknown00, mName) == 0) {
      unknown009 *pFunc = unknown017.unknownd410[i].unknown08;
      for (int j = 0; pFunc[j].unknown00 != 0; j++) {
        if (strcmp(pFunc[j].unknown00, fName) == 0) {
          return (i << 16) | j;
        }
      }
    }
  }
  return -1;
}

int vmOCSearch(const char *name) {
  for (int i = 0; i < 0x30; i++) {
    if (unknown017.unknownd710[i] != 0 && strcmp(unknown017.unknownd710[i]->unknown00, name) == 0) {
      return i;
    }
  }
  return -1;
}

char *vmSysAtrSearch(sSbHeader *pSb, int no) {
  u16 id = *reinterpret_cast<u16 *>(vmSysAtrPoolGet(pSb, no));
  if (id != 0xffff) {
    return vmIdPoolGet(pSb, id);
  }
  return 0;
}

char *vmUsrAtrSearch(sSbHeader *pSb, const char *name);

char *vmAttributeGet(unknown007 *pThread, const char *name) { return vmUsrAtrSearch(pThread->pSb, name); }

int vmThreadNextIdGet() {
  if (unknown017.unknown208 == -1) {
    unknown017.unknown208 = 0;
  }
  return unknown017.unknown208++;
}

unknown007 *vmThreadSearch(int id) {
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown310[i].pSb != 0 && unknown017.unknown310[i].unknown5c == id) {
      return &unknown017.unknown310[i];
    }
  }
  return 0;
}

int vmThreadIsAlive(int id) { return vmThreadSearch(id) != 0; }

int vmThreadRemove(int id);

int vmThreadEnd(int id) { return vmThreadRemove(id); }

int vmThreadRemove(int id) {
  unknown007 *pThread = vmThreadSearch(id);
  if (pThread == 0) {
    return 0;
  }
  pThread->pSb = 0;
  return 1;
}

int vmThreadSleep(int id) {
  unknown007 *pThread = vmThreadSearch(id);
  if (pThread == 0) {
    return 0;
  }
  pThread->unknown60 |= 0x80000000;
  return 1;
}

int vmThreadWakeup(int id) {
  unknown007 *pThread = vmThreadSearch(id);
  if (pThread == 0) {
    return 0;
  }
  pThread->unknown60 &= 0x7fffffff;
  return 1;
}

int vmThreadNumGet() {
  int num = 0;
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown310[i].pSb != 0) {
      num++;
    }
  }
  return num;
}

void vmThreadSleepAll(void *vm) {
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown310[i].pSb == vm) {
      unknown017.unknown310[i].unknown60 |= 0x80000000;
    }
  }
}

void vmThreadWakeupAll(void *vm) {
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown310[i].pSb == vm) {
      unknown017.unknown310[i].unknown60 &= 0x7fffffff;
    }
  }
}

int vmThreadIsFinish(void *vm) {
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown310[i].pSb == vm) {
      return 0;
    }
  }
  return 1;
}

int vmUnlink(void *vm) {
  unknown008 *pPackage = vmPackageSearch(static_cast<sSbHeader *>(vm));
  if (pPackage == 0) {
    return 0;
  }
  int package = vmPackageSearchIdx(static_cast<sSbHeader *>(vm));
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown310[i].unknown2c == package) {
      unknown017.unknown310[i].pSb = 0;
    }
  }
  pPackage->unknown00 = 0;
  return 1;
}

void vmSchedule() {
  int num = 0;
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown310[i].pSb != 0) {
      unknown017.unknown210[num++] = &unknown017.unknown310[i];
    }
  }
  for (int i = num; i < 32; i++) {
    unknown017.unknown210[i] = 0;
  }
}

void vmThreadExec(unknown007 *pThread) {
  if (vmCodeExecSub(pThread) == 3) {
    vmThreadRemove(pThread->unknown5c);
  }
}

void vmExec() {
  vmSchedule();
  unknown017.unknown200 = 0;
  for (int i = 0; i < 32; i++) {
    unknown007 *pThread = unknown017.unknown210[i];
    if (pThread != 0 && pThread->pSb != 0 && pThread->unknown60 < 0x80000000) {
      unknown017.unknown200 = pThread;
      vmThreadExec(pThread);
    }
  }
}

unknown007 *vmThreadCreate(sSbHeader *pSb, int func);

void vmStart(void *vm) {
  sSbHeader *pSb = static_cast<sSbHeader *>(vm);
  vmThreadCreate(pSb, VM_OFFSET(sSbCode, pSb, pSb->codeOfs)->unknown04);
  vmSysAtrSearch(pSb, 0);
}

sSbHeader *vmThreadSBGet(const char *name) {
  for (int i = 0; i < 32; i++) {
    sSbHeader *pSb = unknown017.unknown00[i].unknown00;
    if (pSb != 0) {
      char *id = vmSysAtrSearch(pSb, 0);
      if (id != 0 && strcmp(id, name) == 0) {
        return pSb;
      }
    }
  }
  return 0;
}

void vmArgErr();
void vmExceptionThrow(unknown007 *pThread, int kind);
void vmExceptionProc(unknown007 *pThread);

u8 vmArrayLocalChk(unknown004 *pData) {
  if (pData->unknown00 == 6) {
    return static_cast<u32>(pData->unknown04) >> 31;
  }
  return 0;
}

void splitFixed(float value, int *sign, int *integer, int *fraction) {
  *sign = value < 0.0 ? -1 : 0;
  *integer = static_cast<int>(value);
  *fraction = static_cast<int>((value - static_cast<float>(*integer)) * 1000.0f);
}

int vmArgBoolGet(unknown007 *pThread, unknown004 *pData) {
  u8 type = pData->unknown00;
  if (type != 1 && type != 2) {
    vmArgErr();
  }
  return type != 2;
}

int vmArgIntGet(unknown007 *pThread, unknown004 *pData) {
  if (pData->unknown00 != 3) {
    if (pData->unknown00 == 4) {
      return pData->unknown04_1;
    }
    vmArgErr();
  }
  return pData->unknown04;
}

f32 vmArgFixedGet(unknown007 *pThread, unknown004 *pData) {
  if (pData->unknown00 != 4) {
    if (pData->unknown00 == 3) {
      return pData->unknown04;
    }
    vmArgErr();
  }
  return pData->unknown04_1;
}

const char *vmArgStringGet(unknown007 *pThread, unknown004 *pData) {
  if (pData->unknown00 != 5) {
    vmArgErr();
  }
  return pData->unknown04_2;
}

unknown004 *vmArgArrayGet(unknown007 *pThread, unknown004 *pData) {
  if (pData->unknown00 != 6) {
    vmArgErr();
  }
  return pData;
}

unknown004 *vmArrayGet(unknown007 *pThread, unknown004 *pData, int index) {
  // Decision 62: after the exception the game returns without writing x0 (bl vmMlAssert at 0x7100787bd4, then b at 0x7100787bd8 to the epilogue). With `return 0;` or `return pData;` instead
  // of an unset element: 64 and 65 instructions against 63.
  unknown004 *pElement;
  if (pData->unknown00 == 6) {
    if (index < pData->unknown02) {
      if (pData->unknown04 < 0) {
        return &pThread->unknown50[(pData->unknown04 & 0x7fffffff) + index];
      }
      return &pThread->unknown48[pData->unknown04 + index];
    }
    pThread->unknown14 = *pData;
    pThread->unknown20.unknown00 = 3;
    pThread->unknown20.unknown04 = index;
    vmExceptionThrow(pThread, 5);
  } else {
    pThread->unknown14 = *pData;
    vmExceptionThrow(pThread, 4);
  }
  vmHalt();
  return pElement;
}

unknown004 *vmArgOCGet(unknown007 *pThread, unknown004 *pData) {
  if (pData->unknown00 != 9) {
    vmArgErr();
  }
  return pData;
}

int vmArgOmitChk(unknown007 *pThread, int no) {
  u8 cnt = vmArgCntGet(pThread);
  if (no == 0) {
    vmHalt();
  }
  if (cnt < no) {
    return 1;
  }
  return pThread->unknown50[pThread->reg.sp - no - 1].unknown00 == 0;
}

int vmPropertySearch(unknown013 *pOC, const char *name) {
  int len = strlen(name);
  unknown011 *pProperty = pOC->unknown10;
  if (pProperty != 0) {
    for (int i = 0; pProperty[i].unknown00 != 0; i++) {
      if (len == pProperty[i].unknown18 && strcmp(name, pProperty[i].unknown00) == 0) {
        return i;
      }
    }
  }
  return -1;
}

int vmSelectorSearch(unknown013 *pOC, const char *name) {
  int len = strlen(name);
  unknown012 *pSelector = pOC->unknown18;
  if (pSelector != 0) {
    for (int i = 0; pSelector[i].unknown00 != 0; i++) {
      if (len == pSelector[i].unknown10 && strcmp(name, pSelector[i].unknown00) == 0) {
        return i;
      }
    }
  }
  return -1;
}

void vmBuiltinOCRegist(unknown013 *pOC) {
  unknown012 *pSelector = pOC->unknown18;
  if (pSelector != 0) {
    for (; pSelector->unknown00 != 0; pSelector++) {
      pSelector->unknown10 = strlen(pSelector->unknown00);
    }
  }
  unknown017.unknownd890 = pOC;
}

#line 636
int vmOCRegist(unknown013 *pOC) {
  VM_ASSERT_TEXT(pOC != 0, "pOC != ((void*)0)");
  if (vmOCSearch(pOC->unknown00) != -1) {
    return 1;
  }
  for (int i = 0; i < 0x30; i++) {
    if (unknown017.unknownd710[i] == 0) {
      unknown017.unknownd710[i] = pOC;
      unknown011 *pProperty = pOC->unknown10;
      if (pProperty != 0) {
        for (; pProperty->unknown00 != 0; pProperty++) {
          pProperty->unknown18 = strlen(pProperty->unknown00);
        }
      }
      unknown012 *pSelector = pOC->unknown18;
      if (pSelector != 0) {
        for (; pSelector->unknown00 != 0; pSelector++) {
          pSelector->unknown10 = strlen(pSelector->unknown00);
        }
      }
      return 1;
    }
  }
  return 0;
}

const char *vmOCNameGet(unknown004 *pData) {
  if (pData->unknown00 != 9) {
    vmHalt();
  }
  return unknown017.unknownd710[pData->unknown02]->unknown00;
}

unknown004 *vmArgPtrGet(unknown007 *pThread, int no) {
  u8 cnt = vmArgCntGet(pThread);
  if (no == 0 || cnt < no) {
    vmHalt();
  }
  return &pThread->unknown50[pThread->reg.sp - no - 1];
}

int vmArgFunctionGet(unknown007 *pThread, unknown004 *pData) {
  if (pData->unknown00 != 7) {
    vmArgErr();
  }
  return (pData->unknown02 << 16) | (pData->unknown04 & 0xffff);
}

// Decision 2026-11-14 #16: `package` and `function` place the `add` of the package index before the `sbfiz`
// (0x71007883c4); with both expressions written in the call, or with `package` alone, the `add` comes after the `sbfiz`
// (20 instructions); with `function` alone it is 21. The game never reads its first argument.
int vmThreadGetOC(void *vm, int func, int *id) {
  int package = func >> 16;
  int function = func & 0xffff;
  unknown007 *pThread = vmThreadCreate(unknown017.unknown00[package].unknown00, function);
  if (pThread == 0) {
    return 0;
  }
  pThread->unknown60 |= 0x80000000;
  *id = pThread->unknown5c;
  return 1;
}

char *vmUsrAtrSearch(sSbHeader *pSb, const char *name) {
  unknown001 *pAtr = VM_OFFSET(unknown001, pSb, pSb->unknown38);
  for (int i = 0; i < pAtr->num; i++) {
    char *id = vmIdPoolGet(pSb, *reinterpret_cast<u16 *>(vmUsrAtrPoolGet(pSb, i)));
    if (strcmp(name, id) == 0) {
      return id;
    }
  }
  return 0;
}

int vmFuncFarSearch(const char *mName, const char *fName) {
  for (int i = 0; i < 32; i++) {
    if (unknown017.unknown00[i].unknown08 != 0 && strcmp(unknown017.unknown00[i].unknown08, mName) == 0) {
      sSbHeader *pSb = unknown017.unknown00[i].unknown00;
      unknown001 *pFunc = VM_OFFSET(unknown001, pSb, pSb->unknown1c);
      unknown003 *pEntry = VM_OFFSET(unknown003, pFunc, pFunc->unknown00);
      for (int j = 0; j < pFunc->num; pEntry++, j++) {
        if (strcmp(vmIdPoolGet(pSb, pEntry->unknown00), fName) == 0) {
          return (i << 16) | j;
        }
      }
      return -1;
    }
  }
  return -1;
}

unknown007 *vmThreadCreate(sSbHeader *pSb, int func) {
  for (int idx = 0; idx < 32; idx++) {
    if (unknown017.unknown310[idx].pSb == 0) {
      unknown007 *pThread = &unknown017.unknown310[idx];
      for (int i = 0; i < 32; i++) {
        if (unknown017.unknown210[i] == 0) {
          unknown017.unknown210[i] = pThread;
          break;
        }
      }
      pThread->reg.pc = vmFunctionPoolGet(pSb, func)->unknown0c;
      pThread->reg.sp = 0;
      pThread->reg.unknown08 = 0;
      pThread->unknown0c = 0;
      pThread->unknown10 = 0;
      int package = vmPackageSearchIdx(pSb);
      pThread->unknown2c = package;
      pThread->unknown30 = func;
      pThread->unknown34 = package;
      pThread->pSb = pSb;
      sSbCode *pCode = VM_OFFSET(sSbCode, pSb, pSb->codeOfs);
      pThread->unknown40 = VM_OFFSET(const u8, pCode, pCode->unknown00);
      unknown002 *pStatic = VM_OFFSET(unknown002, pSb, pSb->unknown2c);
      pThread->unknown48 = VM_OFFSET(unknown004, pStatic, pStatic->unknown00);
      pThread->unknown50 = unknown017.unknown1410[idx];
      pThread->stackSize = 0x80;
      pThread->unknown5c = vmThreadNextIdGet();
      pThread->unknown60 = 0;
      pThread->unknown64 = 0;
      pThread->unknown66 = 0;
      pThread->unknown68[0] = 0;
      pThread->unknown68[1] = 0;
      pThread->unknown68[2] = 0;
      pThread->unknown80 = 0;
      return pThread;
    }
  }
  return 0;
}

void vmExceptionProc(unknown007 *pThread) {
  vmDataGet(pThread, pThread->unknown10 + 1, unknown020[pThread->unknown40[pThread->unknown10]].unknown08);
  pThread->reg.pc = pThread->unknown10;
  vmHalt();
}

void vmExceptionThrow(unknown007 *pThread, int kind) {
  pThread->unknown0c = kind;
  pThread->unknown10 = pThread->reg.pc;
  vmExceptionProc(pThread);
}

void vmPluginExceptionThrow(unknown007 *pThread) {
  pThread->unknown0c = 1;
  pThread->unknown10 = pThread->reg.pc;
  vmExceptionProc(pThread);
}

void vmOCExceptionThrow(unknown007 *pThread) {
  pThread->unknown14 = pThread->unknown50[pThread->reg.sp];
  pThread->unknown0c = 2;
  pThread->unknown10 = pThread->reg.pc;
  vmExceptionProc(pThread);
}

void vmArgErr() {
  unknown007 *pThread = unknown017.unknown200;
  u8 code = pThread->unknown40[pThread->reg.pc];
  if (code == VMC_PLUGIN || code == VMC_PLUGIN_W) {
    vmPluginExceptionThrow(pThread);
  } else {
    vmOCExceptionThrow(pThread);
  }
  vmExceptionProc(pThread);
}

void vmInitDataLink(sSbHeader *pSb, unknown004 *pData) {
  switch (pData->unknown00) {
  case OT_STRING:
    pData->unknown04_2 = vmStringPoolGet(pSb, pData->unknown04);
    break;
  case OT_PLUGIN: {
    unknown001 *pPool = VM_OFFSET(unknown001, pSb, pSb->unknown20);
    unknown022 *pEntry = VM_OFFSET(unknown022, pPool, pPool->unknown00) + pData->unknown04;
    pData->unknown02 = pEntry->unknown00;
    pData->unknown04 = pEntry->unknown02;
    break;
  }
  case OT_FUNCTION:
    if (pData->unknown02 == 0) {
      pData->unknown02 = vmPackageSearchIdx(pSb);
    } else {
      unknown001 *pPool = VM_OFFSET(unknown001, pSb, pSb->unknown28);
      unknown022 *pEntry = VM_OFFSET(unknown022, pPool, pPool->unknown00) + pData->unknown04;
      pData->unknown02 = pEntry->unknown00;
      pData->unknown04 = pEntry->unknown02;
    }
    break;
  }
}

const char *scobjectToString(unknown004 *pObject, char *pBuffer) {
  switch (pObject->unknown00) {
  case OT_NIL:
    return "(nil)";
  case OT_TRUE:
    return "(true)";
  case OT_FALSE:
    return "(false)";
  case OT_INT:
    sprintf(pBuffer, "%d", pObject->unknown04);
    return pBuffer;
  case OT_FIXED:
    sprintf(pBuffer, "%f", pObject->unknown04_1);
    return pBuffer;
  case OT_STRING:
    return pObject->unknown04_2;
  case OT_ARRAY:
    return "(array)";
  case OT_FUNCTION:
    return "(function)";
  case OT_PLUGIN:
    return "(plugin)";
  case OT_OC:
    return "(oc)";
  default:
    return "(unknown)";
  }
}

// Inferred types of the functions of the plugin and object class tables, whose members are untyped pointers.
typedef int (*unknown005)(unknown007 *pThread);
typedef int (*unknown015)(unknown007 *pThread, void *pObject, u16 classNo);
typedef void (*unknown016)(unknown007 *pThread, void *pObject, unknown013 *pOC);
typedef int (*unknown021)(unknown007 *pThread, void *pObject, unknown013 *pOC);

// The names vmc_call_entry and vmc_plugin_sub come from the function names of their assertion texts.
#line 2940
static void vmc_call_entry(unknown007 *pThread, int func, u16 package, int retpc) {
  unknown003 *pEntry = vmFunctionPoolGet(pThread->pSb, func);
  int argc = pThread->unknown50[pThread->reg.sp - 1].unknown04;
  if (((argc >> 8) & 0xff) > pEntry->unknown04) {
    vmExceptionThrow(pThread, 8);
    return;
  }
  int num = pEntry->unknown02 - (argc & 0xff);
  if (num > 0) {
    int i = 0;
    do {
      unknown004 *pArg = &pThread->unknown50[pThread->reg.sp - 1 - i + num];
      if (i <= (argc & 0xff)) {
        *pArg = pThread->unknown50[pThread->reg.sp - 1 - i];
      } else {
        pArg->unknown00 = OT_NIL;
      }
    } while (i++ < pEntry->unknown02);
    pThread->reg.sp += num;
    argc = (argc & 0xff00) | (pEntry->unknown02 & 0xff);
  }
  unknown004 *pData = &pThread->unknown50[pThread->reg.sp - 1];
  pData->unknown00 = OT_SYS;
  pData->unknown02 = argc;
  pData->unknown04 = pThread->reg.unknown08;
  pData = vmStackNextGet(pThread);
  pData->unknown00 = OT_SYS;
  pData->unknown02 = package;
  pData->unknown04 = pThread->reg.pc;
  pData = vmStackNextGet(pThread);
  pData->unknown00 = OT_SYS;
  pData->unknown02 = package;
  pData->unknown04 = retpc;
  pThread->reg.unknown08 = pThread->reg.sp;
  pThread->reg.pc = pEntry->unknown0c;
  if (pEntry->unknown08 != 0xffff) {
    unknown023 *pLocal = reinterpret_cast<unknown023 *>(vmLocalPoolGet(pThread->pSb, pEntry->unknown08));
    unknown004 *pInit = VM_OFFSET(unknown004, pLocal, pLocal->unknown00);
    int size = sizeof(unknown004) * pLocal->num;
    memcpy(&pThread->unknown50[pThread->reg.sp], pInit, size);
    pThread->reg.sp += pLocal->num;
    for (int i = 0; i < pLocal->num; i++) {
      if (pThread->unknown50[pThread->reg.unknown08 + i].unknown00 == OT_ARRAY) {
        pThread->unknown50[pThread->reg.unknown08 + i].unknown04 = (pThread->unknown50[pThread->reg.unknown08 + i].unknown04 + pThread->reg.unknown08) ^ 0x80000000;
      }
    }
  }
#line 2949
  assert(pThread->reg.sp < pThread->stackSize && pThread->reg.sp >= 0);
  pThread->unknown80++;
}

// Checks what a native function did and returns from its call.
#line 2960
static int vmc_plugin_sub(unknown007 *pThread, int argc, int result, int retpc, int size) {
  if (pThread->unknown0c != 0) {
    return 0;
  }
  if (pThread->unknown64 != 0) {
    return 1;
  }
  if (result > 1 || ((argc >> 8) & 0xff) > result) {
    vmExceptionThrow(pThread, 8);
    return 0;
  }
  int sp = pThread->reg.sp;
  pThread->reg.sp -= (argc & 0xff) + 1 + result;
  if ((argc >> 8) & 0xff) {
    vmPush(pThread, &pThread->unknown50[sp - 1]);
  }
#line 2991
  assert(pThread->reg.sp < pThread->stackSize && pThread->reg.sp >= 0);
  pThread->reg.pc = retpc + size;
  return 0;
}

// Inferred role: calls a plugin function; original name unknown.
static int unknown024(unknown007 *pThread, int package, int func, int retpc) {
  int argc = pThread->unknown50[pThread->reg.sp - 1].unknown04;
  pThread->unknown64 = 0;
  int result = reinterpret_cast<unknown005>(unknown017.unknownd410[package].unknown08[func].unknown08)(pThread);
  return vmc_plugin_sub(pThread, argc, result, retpc, 0);
}

// Inferred role: makes a package the one the thread runs; original name unknown.
static void unknown025(unknown007 *pThread, int package) {
  pThread->unknown34 = package;
  sSbHeader *pSb = unknown017.unknown00[package].unknown00;
  pThread->pSb = pSb;
  sSbCode *pCode = VM_OFFSET(sSbCode, pSb, pSb->codeOfs);
  pThread->unknown40 = VM_OFFSET(const u8, pCode, pCode->unknown00);
  unknown002 *pStatic = VM_OFFSET(unknown002, pSb, pSb->unknown2c);
  pThread->unknown48 = VM_OFFSET(unknown004, pStatic, pStatic->unknown00);
}

// Inferred role: stores into an array element; returns 0 after an exception. Original name unknown.
static int unknown027(unknown007 *pThread, unknown004 *pData, int index, unknown004 *pValue) {
  // The three exits write out vmExceptionThrow (ruling 8): with calls of it this helper is inlined into both users (cost 250 against the threshold 275; written out 610), the game keeps it out of
  // line.
  if (pData->unknown00 != OT_ARRAY) {
    pThread->unknown14 = *pData;
    pThread->unknown0c = 4;
    pThread->unknown10 = pThread->reg.pc;
    vmExceptionProc(pThread);
    return 0;
  }
  if (pData->unknown02 <= index) {
    pThread->unknown14 = *pData;
    pThread->unknown20.unknown00 = OT_INT;
    pThread->unknown20.unknown04 = index;
    pThread->unknown0c = 5;
    pThread->unknown10 = pThread->reg.pc;
    vmExceptionProc(pThread);
    return 0;
  }
  unknown004 *pElement;
  if (pData->unknown04 < 0) {
    pElement = &pThread->unknown50[(pData->unknown04 & 0x7fffffff) + index];
  } else {
    pElement = &pThread->unknown48[pData->unknown04 + index];
  }
  if (pElement->unknown00 == OT_ARRAY) {
    pThread->unknown14 = *pData;
    pThread->unknown20.unknown00 = OT_INT;
    pThread->unknown20.unknown04 = index;
    pThread->unknown0c = 5;
    pThread->unknown10 = pThread->reg.pc;
    vmExceptionProc(pThread);
    return 0;
  }
  *pElement = *pValue;
  return 1;
}

void vmArraySet(unknown007 *pThread, unknown004 *pData, int index, unknown004 *pValue) {
  if (!unknown027(pThread, pData, index, pValue)) {
    vmHalt();
  }
}

// Inferred role: makes a value a string; original name unknown.
static void unknown028(unknown004 *pData, const char *value) {
  pData->unknown00 = OT_STRING;
  pData->unknown02 = strlen(value);
  pData->unknown04_2 = value;
}

// Inferred role: binary operator on two fixed values; original name unknown.
static int unknown030(int code, f32 value1, f32 value2, unknown004 *pResult) {
  if (code <= VMC_L_SHIFT) {
    f32 value;
    switch (code) {
    case VMC_ADD:
      value = value1 + value2;
      break;
    case VMC_SUB:
      value = value1 - value2;
      break;
    case VMC_MUL:
      value = value1 * value2;
      break;
    case VMC_DIV:
      if (value2 == 0.0f) {
        return 3;
      }
      value = value1 / value2;
      break;
    default:
      return 7;
    }
    pResult->unknown04_1 = value;
    pResult->unknown00 = OT_FIXED;
  } else {
    switch (code) {
    case VMC_EQ:
      if (!(value1 == value2)) {
        pResult->unknown00 = OT_FALSE;
        return 0;
      }
      break;
    case VMC_NE:
      if (!(value1 != value2)) {
        pResult->unknown00 = OT_FALSE;
        return 0;
      }
      break;
    case VMC_GT:
      if (!(value1 > value2)) {
        pResult->unknown00 = OT_FALSE;
        return 0;
      }
      break;
    case VMC_LT:
      if (!(value1 < value2)) {
        pResult->unknown00 = OT_FALSE;
        return 0;
      }
      break;
    case VMC_GE:
      if (!(value1 >= value2)) {
        pResult->unknown00 = OT_FALSE;
        return 0;
      }
      break;
    case VMC_LE:
      if (!(value1 <= value2)) {
        pResult->unknown00 = OT_FALSE;
        return 0;
      }
      break;
    default:
      return 7;
    }
    pResult->unknown00 = OT_TRUE;
  }
  return 0;
}

// Inferred role: binary operator on two integers; original name unknown.
static int unknown032(int code, int value1, int value2, unknown004 *pResult) {
  if (code <= VMC_L_SHIFT) {
    switch (code) {
    case VMC_ADD:
      pResult->unknown04 = value1 + value2;
      pResult->unknown00 = OT_INT;
      return 0;
    case VMC_SUB:
      pResult->unknown04 = value1 - value2;
      pResult->unknown00 = OT_INT;
      return 0;
    case VMC_MUL:
      pResult->unknown04 = value1 * value2;
      pResult->unknown00 = OT_INT;
      return 0;
    case VMC_DIV:
      if (value2 == 0) {
        return 3;
      }
      pResult->unknown04 = value1 / value2;
      pResult->unknown00 = OT_INT;
      return 0;
    case VMC_MOD:
      if (value2 == 0) {
        return 3;
      }
      pResult->unknown04 = value1 % value2;
      pResult->unknown00 = OT_INT;
      return 0;
    case VMC_OR:
      pResult->unknown04 = value1 | value2;
      pResult->unknown00 = OT_INT;
      return 0;
    case VMC_AND:
      pResult->unknown04 = value1 & value2;
      pResult->unknown00 = OT_INT;
      return 0;
    case VMC_R_SHIFT:
      pResult->unknown04 = value1 >> value2;
      pResult->unknown00 = OT_INT;
      return 0;
    case VMC_L_SHIFT:
      pResult->unknown04 = value1 << value2;
      pResult->unknown00 = OT_INT;
      return 0;
    default:
      return 7;
    }
  }
  switch (code) {
  case VMC_EQ:
    if (!(value1 == value2)) {
      pResult->unknown00 = OT_FALSE;
      return 0;
    }
    break;
  case VMC_NE:
    if (!(value1 != value2)) {
      pResult->unknown00 = OT_FALSE;
      return 0;
    }
    break;
  case VMC_GT:
    if (!(value1 > value2)) {
      pResult->unknown00 = OT_FALSE;
      return 0;
    }
    break;
  case VMC_LT:
    if (!(value1 < value2)) {
      pResult->unknown00 = OT_FALSE;
      return 0;
    }
    break;
  case VMC_GE:
    if (!(value1 >= value2)) {
      pResult->unknown00 = OT_FALSE;
      return 0;
    }
    break;
  case VMC_LE:
    if (!(value1 <= value2)) {
      pResult->unknown00 = OT_FALSE;
      return 0;
    }
    break;
  default:
    return 7;
  }
  pResult->unknown00 = OT_TRUE;
  return 0;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match
// proves; rename if a sibling build gives a symbol. User: vmCodeExecSub (0x7100789178). Written out in the string case it is
// 2137 instructions against 2132.
static int compareStrings(int code, const char *value1, const char *value2, unknown004 *pResult) {
  int isFalse;
  if (code == VMC_EQ) {
    isFalse = strcmp(value1, value2) != 0;
  } else if (code == VMC_NE) {
    isFalse = strcmp(value1, value2) == 0;
  } else {
    return 7;
  }
  pResult->unknown00 = isFalse ? OT_FALSE : OT_TRUE;
  return 0;
}

// Inferred role: turns an integer value into a fixed one; original name unknown.
static void unknown034(unknown004 *pData) {
  f32 value = pData->unknown04;
  pData->unknown00 = OT_FIXED;
  pData->unknown04_1 = value;
}

// Inferred role: binary operator on two stack values, returns the exception kind; original name unknown.
static int unknown031(int code, unknown004 *pData1, unknown004 *pData2, unknown004 *pResult) {
  int type1 = pData1->unknown00;
  int type2 = pData2->unknown00;
  switch (type1) {
  case OT_TRUE:
  case OT_FALSE:
    if (type2 == OT_TRUE || type2 == OT_FALSE) {
      int isFalse;
      switch (code) {
      case VMC_EQ:
        isFalse = type1 != type2;
        break;
      case VMC_NE:
        isFalse = type1 == type2;
        break;
      case VMC_L_OR:
        isFalse = type1 != OT_TRUE && type2 != OT_TRUE;
        break;
      case VMC_L_AND:
        isFalse = type1 != OT_TRUE || type2 != OT_TRUE;
        break;
      default:
        return 7;
      }
      pResult->unknown00 = isFalse ? OT_FALSE : OT_TRUE;
      return 0;
    }
    return 7;
  case OT_INT:
    switch (type2) {
    case OT_INT:
      return unknown032(code, pData1->unknown04, pData2->unknown04, pResult);
    case OT_FIXED:
      unknown034(pData1);
      return unknown030(code, pData1->unknown04_1, pData2->unknown04_1, pResult);
    case OT_NIL:
      if (code == VMC_EQ) {
        pResult->unknown00 = OT_FALSE;
      } else if (code == VMC_NE) {
        pResult->unknown00 = OT_TRUE;
      } else {
        return 7;
      }
      return 0;
    default:
      return 7;
    }
  case OT_FIXED:
    switch (type2) {
    case OT_FIXED:
      return unknown030(code, pData1->unknown04_1, pData2->unknown04_1, pResult);
    case OT_INT:
      unknown034(pData2);
      return unknown030(code, pData1->unknown04_1, pData2->unknown04_1, pResult);
    case OT_NIL:
      if (code == VMC_EQ) {
        pResult->unknown00 = OT_FALSE;
      } else if (code == VMC_NE) {
        pResult->unknown00 = OT_TRUE;
      } else {
        return 7;
      }
      return 0;
    default:
      return 7;
    }
  case OT_STRING:
    switch (type2) {
    case OT_STRING:
      return compareStrings(code, pData1->unknown04_2, pData2->unknown04_2, pResult);
    case OT_NIL:
      if (code == VMC_EQ) {
        pResult->unknown00 = OT_FALSE;
      } else if (code == VMC_NE) {
        pResult->unknown00 = OT_TRUE;
      } else {
        return 7;
      }
      return 0;
    default:
      return 7;
    }
  default:
    if (type2 == OT_NIL || type1 == OT_NIL) {
      int isFalse;
      if (code == VMC_EQ) {
        isFalse = type1 != type2;
      } else if (code == VMC_NE) {
        isFalse = type1 == type2;
      } else {
        return 7;
      }
      pResult->unknown00 = isFalse ? OT_FALSE : OT_TRUE;
      return 0;
    }
    return 7;
  }
}

#line 1740
int vmCodeExecSub(unknown007 *pThread) {
  unknown004 data;
  int result;
  do {
    result = 0;
    int pc = pThread->reg.pc;
    u8 code = pThread->unknown40[pc];
#line 1754
    assert(code < VMC_MAX);
    switch (code) {
    case VMC_ADD:
    case VMC_SUB:
    case VMC_MUL:
    case VMC_DIV:
    case VMC_MOD:
    case VMC_OR:
    case VMC_AND:
    case VMC_R_SHIFT:
    case VMC_L_SHIFT:
    case VMC_EQ:
    case VMC_NE:
    case VMC_GT:
    case VMC_LT:
    case VMC_GE:
    case VMC_LE:
    case VMC_L_OR:
    case VMC_L_AND: {
      unknown004 *pData1 = vmStackPrevGet(pThread);
      unknown004 *pData2 = vmStackPrevGet(pThread);
      int error = unknown031(code, pData1, pData2, &data);
      if (error != 0) {
        pThread->unknown14 = *pData1;
        pThread->unknown20 = *pData2;
        vmExceptionThrow(pThread, error);
        return 0;
      }
      vmPush(pThread, &data);
      pThread->reg.pc++;
      break;
    }
    case VMC_CONST_0:
    case VMC_CONST_1:
    case VMC_CONST_2:
    case VMC_CONST_3:
    case VMC_CONST_4: {
      unknown004 *pData = vmStackNextGet(pThread);
      pData->unknown00 = OT_INT;
      pData->unknown04 = code - VMC_CONST_0;
      pThread->reg.pc++;
      break;
    }
    case VMC_LD_0:
    case VMC_LD_1:
    case VMC_LD_2:
    case VMC_LD_3:
      vmPush(pThread, &pThread->unknown50[pThread->reg.unknown08 + code - VMC_LD_0]);
      pThread->reg.pc++;
      break;
    case VMC_ST_0:
    case VMC_ST_1:
    case VMC_ST_2:
    case VMC_ST_3: {
      unknown004 *pDst = &pThread->unknown50[pThread->reg.unknown08 + code - VMC_ST_0];
      *pDst = *vmStackPrevGet(pThread);
      pThread->reg.pc++;
      break;
    }
    case VMC_LD_ARG_0:
    case VMC_LD_ARG_1:
    case VMC_LD_ARG_2:
    case VMC_LD_ARG_3:
      vmPush(pThread, &pThread->unknown50[pThread->reg.unknown08 - 4 - (code - VMC_LD_ARG_0)]);
      pThread->reg.pc++;
      break;
    case VMC_ST_ARG_0:
    case VMC_ST_ARG_1:
    case VMC_ST_ARG_2:
    case VMC_ST_ARG_3: {
      unknown004 *pDst = &pThread->unknown50[pThread->reg.unknown08 - 4 - (code - VMC_ST_ARG_0)];
      *pDst = *vmStackPrevGet(pThread);
      pThread->reg.pc++;
      break;
    }
    // Its place is part of the match: written after VMC_GET_OC, that case reads reg.pc once where the game reads it twice.
    case VMC_ST_ARG_OMIT: {
      int no = -4 - vmDataGet1(pThread, pThread->reg.pc + 1);
      unknown004 *pData = vmStackPrevGet(pThread);
      unknown004 *pArg = &pThread->unknown50[pThread->reg.unknown08 + no];
      if (pArg->unknown00 == OT_NIL) {
        *pArg = *pData;
      }
      pThread->reg.pc += 2;
      break;
    }
    case VMC_CALL_FAR:
    case VMC_CALL_FAR_W: {
      unknown001 *pPool = VM_OFFSET(unknown001, pThread->pSb, pThread->pSb->unknown28);
      unknown022 *pEntries = VM_OFFSET(unknown022, pPool, pPool->unknown00);
      int no = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      unknown022 *pEntry = &pEntries[no];
      int func = pEntry->unknown02;
      int package = pEntry->unknown00;
      int retpc = pThread->reg.pc + unknown020[code].unknown08 + 1;
      int oldPackage = pThread->unknown34;
      unknown025(pThread, package);
      vmc_call_entry(pThread, func, oldPackage, retpc);
      break;
    }
    case VMC_GET_OC:
    case VMC_GET_OC_W: {
      unknown001 *pPool = VM_OFFSET(unknown001, pThread->pSb, pThread->pSb->unknown24);
      u16 *pEntries = VM_OFFSET(u16, pPool, pPool->unknown00);
      int no = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      int argc = pThread->unknown50[pThread->reg.sp - 1].unknown04;
      pThread->unknown64 = 0;
      int ret = reinterpret_cast<unknown015>(unknown017.unknownd710[pEntries[no]]->unknown08)(pThread, 0, pEntries[no]);
      result = vmc_plugin_sub(pThread, argc, ret, pThread->reg.pc + 1, unknown020[code].unknown08);
      break;
    }
    case VMC_INC:
    case VMC_DEC: {
      unknown004 *pData = &pThread->unknown50[pThread->reg.sp - 1];
      if (pData->unknown00 != OT_INT) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 6);
        return 0;
      }
      if (code == VMC_INC) {
        pData->unknown04++;
      } else {
        pData->unknown04--;
      }
      pThread->reg.pc++;
      break;
    }
    case VMC_POOL_INT:
    case VMC_POOL_INT_W: {
      sSbHeader *pSb = pThread->pSb;
      int value = vmIntPoolGet(pSb, vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08));
      unknown004 *pData = vmStackNextGet(pThread);
      pData->unknown00 = OT_INT;
      pData->unknown04 = value;
      pThread->reg.pc += unknown020[code].unknown08;
      pThread->reg.pc++;
      break;
    }
    case VMC_POOL_FIXED:
    case VMC_POOL_FIXED_W: {
      sSbHeader *pSb = pThread->pSb;
      f32 value = vmFixedPoolGet(pSb, vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08));
      unknown004 *pData = vmStackNextGet(pThread);
      pData->unknown00 = OT_FIXED;
      pData->unknown04_1 = value;
      pThread->reg.pc += unknown020[code].unknown08;
      pThread->reg.pc++;
      break;
    }
    case VMC_POOL_STR:
    case VMC_POOL_STR_W: {
      sSbHeader *pSb = pThread->pSb;
      char *value = vmStringPoolGet(pSb, vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08));
      unknown028(vmStackNextGet(pThread), value);
      pThread->reg.pc += unknown020[code].unknown08;
      pThread->reg.pc++;
      break;
    }
    case VMC_LD_FUNC:
    case VMC_LD_FUNC_W: {
      unknown004 *pData = vmStackNextGet(pThread);
      pData->unknown00 = OT_FUNCTION;
      pData->unknown02 = pThread->unknown34;
      pData->unknown04 = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      pThread->reg.pc += unknown020[code].unknown08;
      pThread->reg.pc++;
      break;
    }
    case VMC_LD_PLUGIN:
    case VMC_LD_PLUGIN_W: {
      unknown001 *pPool = VM_OFFSET(unknown001, pThread->pSb, pThread->pSb->unknown20);
      unknown022 *pEntries = VM_OFFSET(unknown022, pPool, pPool->unknown00);
      int no = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      unknown004 *pData = vmStackNextGet(pThread);
      pData->unknown00 = OT_PLUGIN;
      unknown022 *pEntry = &pEntries[no];
      pData->unknown02 = pEntry->unknown00;
      pData->unknown04 = pEntry->unknown02;
      pThread->reg.pc += unknown020[code].unknown08;
      pThread->reg.pc++;
      break;
    }
    case VMC_LD_FUNC_FAR:
    case VMC_LD_FUNC_FAR_W: {
      unknown001 *pPool = VM_OFFSET(unknown001, pThread->pSb, pThread->pSb->unknown28);
      unknown022 *pEntries = VM_OFFSET(unknown022, pPool, pPool->unknown00);
      int no = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      unknown004 *pData = vmStackNextGet(pThread);
      pData->unknown00 = OT_FUNCTION;
      unknown022 *pEntry = &pEntries[no];
      pData->unknown02 = pEntry->unknown00;
      pData->unknown04 = pEntry->unknown02;
      pThread->reg.pc += unknown020[code].unknown08;
      pThread->reg.pc++;
      break;
    }
    case VMC_PLUGIN:
    case VMC_PLUGIN_W: {
      unknown001 *pPool = VM_OFFSET(unknown001, pThread->pSb, pThread->pSb->unknown20);
      unknown022 *pEntries = VM_OFFSET(unknown022, pPool, pPool->unknown00);
      int no = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      unknown022 *pEntry = &pEntries[no];
      result = unknown024(pThread, pEntry->unknown00, pEntry->unknown02, pThread->reg.pc + unknown020[code].unknown08 + 1);
      break;
    }
    case VMC_GETTER:
    case VMC_GETTER_W: {
      int no = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      unknown004 *pData = vmStackPrevGet(pThread);
      if (pData->unknown00 != OT_OC) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 11);
        return 0;
      }
      unknown013 *pOC = unknown017.unknownd710[pData->unknown02];
      int i = vmPropertySearch(pOC, vmIdPoolGet(pThread->pSb, no));
      if (i < 0) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 13);
        return 0;
      }
      unknown016 getter = reinterpret_cast<unknown016>(pOC->unknown10[i].unknown08);
      if (getter == 0) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 14);
        return 0;
      }
      getter(pThread, pData->unknown04_4, pOC);
      pThread->reg.pc += code == VMC_GETTER ? 2 : 3;
      break;
    }
    case VMC_SETTER:
    case VMC_SETTER_W: {
      int no = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      unknown004 *pData = vmStackPrevGet(pThread);
      if (pData->unknown00 != OT_OC) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 11);
        return 0;
      }
      unknown013 *pOC = unknown017.unknownd710[pData->unknown02];
      int i = vmPropertySearch(pOC, vmIdPoolGet(pThread->pSb, no));
      if (i < 0) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 13);
        return 0;
      }
      unknown016 setter = reinterpret_cast<unknown016>(pOC->unknown10[i].unknown10);
      if (setter == 0) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 14);
        return 0;
      }
      setter(pThread, pData->unknown04_4, pOC);
      pThread->reg.sp--;
      pThread->reg.pc += code == VMC_SETTER ? 2 : 3;
      break;
    }
    case VMC_SEND:
    case VMC_SEND_W: {
      int no = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      unknown004 *pData = vmStackPrevGet(pThread);
      if (pData->unknown00 != OT_OC) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 11);
        return 0;
      }
      int argc = pThread->unknown50[pThread->reg.sp - 1].unknown04;
      unknown013 *pOC = unknown017.unknownd710[pData->unknown02];
      char *name = vmIdPoolGet(pThread->pSb, no);
      void *pFunc;
      int i = vmSelectorSearch(pOC, name);
      if (i >= 0) {
        pFunc = pOC->unknown18[i].unknown08;
      } else {
        unknown013 *pBuiltin = unknown017.unknownd890;
        if (pBuiltin == 0 || (i = vmSelectorSearch(pBuiltin, vmIdPoolGet(pThread->pSb, no))) < 0) {
          pThread->unknown14 = *pData;
          vmExceptionThrow(pThread, 12);
          return 0;
        }
        pFunc = pBuiltin->unknown18[i].unknown08;
      }
      pThread->unknown64 = 0;
      int ret = reinterpret_cast<unknown021>(pFunc)(pThread, pData->unknown04_4, pOC);
      result = vmc_plugin_sub(pThread, argc, ret, pThread->reg.pc + 1, unknown020[code].unknown08);
      if (result == 1) {
        pThread->reg.sp++;
      }
      break;
    }
    case VMC_BP:
      pThread->reg.pc++;
      break;
    case VMC_NOP:
      pThread->reg.pc++;
      break;
    case VMC_CONST_I: {
      unknown004 *pData = vmStackNextGet(pThread);
      pData->unknown00 = OT_INT;
      pData->unknown04 = vmDataGet1(pThread, pThread->reg.pc + 1);
      pThread->reg.pc += 2;
      break;
    }
    case VMC_CONST_I_W: {
      unknown004 *pData = vmStackNextGet(pThread);
      pData->unknown00 = OT_INT;
      pData->unknown04 = vmDataGet2(pThread, pThread->reg.pc + 1);
      pThread->reg.pc += 3;
      break;
    }
    case VMC_ST: {
      unknown004 *pDst = &pThread->unknown50[pThread->reg.unknown08 + vmDataGet1(pThread, pThread->reg.pc + 1)];
      *pDst = *vmStackPrevGet(pThread);
      pThread->reg.pc += 2;
      break;
    }
    case VMC_LD_ARG:
      vmPush(pThread, &pThread->unknown50[pThread->reg.unknown08 - 4 - vmDataGet1(pThread, pThread->reg.pc + 1)]);
      pThread->reg.pc += 2;
      break;
    case VMC_ST_ARG: {
      int no = -4 - vmDataGet1(pThread, pThread->reg.pc + 1);
      unknown004 *pDst = &pThread->unknown50[pThread->reg.unknown08 + no];
      *pDst = *vmStackPrevGet(pThread);
      pThread->reg.pc += 2;
      break;
    }
    case VMC_LD_STATIC:
      vmPush(pThread, &pThread->unknown48[vmDataGet1(pThread, pThread->reg.pc + 1)]);
      pThread->reg.pc += 2;
      break;
    case VMC_LD_STATIC_W:
      vmPush(pThread, &pThread->unknown48[vmDataGet2(pThread, pThread->reg.pc + 1)]);
      pThread->reg.pc += 3;
      break;
    case VMC_ST_STATIC: {
      unknown004 *pDst = &pThread->unknown48[vmDataGet1(pThread, pThread->reg.pc + 1)];
      *pDst = *vmStackPrevGet(pThread);
      pThread->reg.pc += 2;
      break;
    }
    case VMC_ST_STATIC_W: {
      unknown004 *pDst = &pThread->unknown48[vmDataGet2(pThread, pThread->reg.pc + 1)];
      *pDst = *vmStackPrevGet(pThread);
      pThread->reg.pc += 3;
      break;
    }
    case VMC_ST_AR: {
      unknown004 *pIndex = vmStackPrevGet(pThread);
      unknown004 *pArray = vmStackPrevGet(pThread);
      unknown004 *pValue = vmStackPrevGet(pThread);
      if (!unknown027(pThread, pArray, pIndex->unknown04, pValue)) {
        return 0;
      }
      pThread->reg.pc++;
      break;
    }
    case VMC_LD_NIL:
      vmStackNextGet(pThread)->unknown00 = OT_NIL;
      pThread->reg.pc++;
      break;
    case VMC_NOT: {
      unknown004 *pData = &pThread->unknown50[pThread->reg.sp - 1];
      if (pData->unknown00 != OT_INT) {
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 6);
        return 0;
      }
      pData->unknown04 = ~pData->unknown04;
      pThread->reg.pc++;
      break;
    }
    case VMC_JPF: {
      unknown004 *pData = vmStackPrevGet(pThread);
      switch (pData->unknown00) {
      case OT_FALSE: {
        int offset = vmDataGet2(pThread, pThread->reg.pc + 1);
        if (offset & 0x8000) {
          offset |= 0xffff0000;
        }
        pThread->reg.pc += offset;
        break;
      }
      case OT_TRUE:
        pThread->reg.pc += 3;
        break;
      default:
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 9);
        return 0;
      }
      break;
    }
    case VMC_CALL:
      vmc_call_entry(pThread, vmDataGet1(pThread, pThread->reg.pc + 1), pThread->unknown34, pThread->reg.pc + 2);
      break;
    case VMC_CALL_W:
      vmc_call_entry(pThread, vmDataGet2(pThread, pThread->reg.pc + 1), pThread->unknown34, pThread->reg.pc + 3);
      break;
    case VMC_RET: {
      int bp = pThread->reg.unknown08;
      unknown004 *pFrame = &pThread->unknown50[bp - 3];
      int argc = pFrame->unknown02;
      int base = pFrame->unknown04;
      int sp = pThread->reg.sp;
      pThread->reg.sp = bp - 3 - (argc & 0xff);
      pThread->reg.pc = pThread->unknown50[bp - 1].unknown04;
      int package = pThread->unknown50[bp - 1].unknown02;
      pThread->reg.unknown08 = base;
      if (argc & 0xff00) {
        vmPush(pThread, &pThread->unknown50[sp - 1]);
      }
      if (package != pThread->unknown34) {
        unknown025(pThread, package);
      }
#line 2260
      VM_ASSERT_TEXT(pThread->reg.pc <= VM_OFFSET(sSbCode, pThread->pSb, pThread->pSb->codeOfs)->max, "pThread->reg.pc <= ((sSbCode*)((u8*)pThread->pSb+((sSbHeader*)pThread->pSb)->codeOfs))->max");
#line 2262
      assert(pThread->reg.sp < pThread->stackSize && pThread->reg.sp >= 0);
      if (pThread->unknown80 > 0) {
        pThread->unknown80--;
      }
      break;
    }
    case VMC_SWITCH: {
      int num = vmDataGet(pThread, pThread->reg.pc + 1, unknown020[code].unknown08);
      int value = vmStackPrevGet(pThread)->unknown04;
      int table = pThread->reg.pc + 6;
      int offset = vmDataGet4(pThread, pThread->reg.pc + 2);
      int lo = 0;
      while (lo < num) {
        int mid = (lo + num) / 2;
        int entry = table + mid * 8;
        int key = vmDataGet4(pThread, entry);
        if (value > key) {
          lo = mid + 1;
        } else if (value < key) {
          num = mid;
        } else {
          offset = vmDataGet4(pThread, entry + 4);
          break;
        }
      }
      pThread->reg.pc += offset;
      break;
    }
    case VMC_LD:
      vmPush(pThread, &pThread->unknown50[pThread->reg.unknown08 + vmDataGet1(pThread, pThread->reg.pc + 1)]);
      pThread->reg.pc += 2;
      break;
    case VMC_LD_AR: {
      unknown004 *pIndex = vmStackPrevGet(pThread);
      unknown004 *pArray = vmStackPrevGet(pThread);
      int index = pIndex->unknown04;
      if (pArray->unknown00 == OT_ARRAY) {
        if (pArray->unknown02 > index) {
          vmPush(pThread, pArray->unknown04 < 0 ? &pThread->unknown50[(pArray->unknown04 & 0x7fffffff) + index] : &pThread->unknown48[pArray->unknown04 + index]);
          pThread->reg.pc++;
          break;
        }
        pThread->unknown14 = *pArray;
        pThread->unknown20.unknown00 = OT_INT;
        pThread->unknown20.unknown04 = index;
        vmExceptionThrow(pThread, 5);
      } else {
        pThread->unknown14 = *pArray;
        vmExceptionThrow(pThread, 4);
      }
      return 0;
    }
    case VMC_LD_TRUE:
      vmStackNextGet(pThread)->unknown00 = OT_TRUE;
      pThread->reg.pc++;
      break;
    case VMC_LD_FALSE:
      vmStackNextGet(pThread)->unknown00 = OT_FALSE;
      pThread->reg.pc++;
      break;
    case VMC_MINUS: {
      unknown004 *pData = &pThread->unknown50[pThread->reg.sp - 1];
      switch (pData->unknown00) {
      case OT_INT:
        pData->unknown04 = -pData->unknown04;
        break;
      case OT_FIXED:
        pData->unknown04_1 = -pData->unknown04_1;
        break;
      default:
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 6);
        return 0;
      }
      pThread->reg.pc++;
      break;
    }
    case VMC_L_NOT: {
      unknown004 *pData = &pThread->unknown50[pThread->reg.sp - 1];
      switch (pData->unknown00) {
      case OT_TRUE:
        pData->unknown00 = OT_FALSE;
        break;
      case OT_FALSE:
        pData->unknown00 = OT_TRUE;
        break;
      default:
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 6);
        return 0;
      }
      pThread->reg.pc++;
      break;
    }
    case VMC_JMP: {
      int offset = vmDataGet2(pThread, pThread->reg.pc + 1);
      if (offset & 0x8000) {
        offset |= 0xffff0000;
      }
      pThread->reg.pc += offset;
      break;
    }
    case VMC_CALL_IND: {
      unknown004 *pData = vmStackPrevGet(pThread);
      switch (pData->unknown00) {
      case OT_FUNCTION: {
        int oldPackage = pThread->unknown34;
        int package = pData->unknown02;
        int func = pData->unknown04;
        int retpc = pThread->reg.pc + 1;
        if (oldPackage != package) {
          unknown025(pThread, package);
        }
        vmc_call_entry(pThread, func, oldPackage, retpc);
        break;
      }
      case OT_PLUGIN:
        // The game passes the opcode where unknown024 takes the package.
        result = unknown024(pThread, code, pData->unknown02, pData->unknown04);
        break;
      default:
        pThread->unknown14 = *pData;
        vmExceptionThrow(pThread, 10);
        return 0;
      }
      break;
    }
    case VMC_NEXT:
      pThread->reg.pc++;
      result = 2;
      break;
    case VMC_TYPEOF: {
      unknown004 *pData = &pThread->unknown50[pThread->reg.sp - 1];
      int type = pData->unknown00;
#line 2454
      assert(type < OT_SYS);
      unknown028(pData, getScTypeName(type));
      pThread->reg.pc++;
      break;
    }
    case VMC_SIZEOF: {
      unknown004 *pData = &pThread->unknown50[pThread->reg.sp - 1];
      int size = 1;
      if (pData->unknown00 == OT_ARRAY) {
        size = pData->unknown02;
      }
      pData->unknown00 = OT_INT;
      pData->unknown04 = size;
      pThread->reg.pc++;
      break;
    }
    case VMC_EXIT:
      result = 3;
      break;
    }
    if (result == 1) {
      pThread->unknown60 = 1;
      pThread->reg.pc = pc;
    } else {
      pThread->unknown60 = 0;
      pThread->unknown66 = 0;
    }
    if (pThread->pSb == 0) {
      result = 3;
    }
  } while (result == 0);
  return result;
}

#line 1702
void vmThreadStart(unknown007 *pSrc, int id) {
  unknown007 *pNew = vmThreadSearch(id);
#line 785
  assert(pNew);
  int num = vmArgCntGet(pSrc) + 1;
  memcpy(&pNew->unknown50[pNew->reg.sp], &pSrc->unknown50[pSrc->reg.sp - num], sizeof(unknown004) * num);
  pNew->reg.sp += num;
  pNew->unknown50[pNew->reg.sp - 1].unknown04 = num - 1;
  vmc_call_entry(pNew, pNew->unknown30, pNew->unknown34, 0);
  pNew->unknown60 &= 0x7fffffff;
#line 799
  assert(pNew->reg.sp < pNew->stackSize && pNew->reg.sp >= 0);
}

// Scrambles the code strings in place, four bytes at a time: each byte takes the two low bits of the byte before it.
void encodeScrambleSub(u32 *pWord, int size) {
  for (int i = 0; i < size; i += 4, pWord++) {
    u8 b[4];
    for (int k = 0; k < 4; k++) {
      b[k] = reinterpret_cast<u8 *>(pWord)[k];
    }
    u8 carry = 0;
    for (int j = 0; j < 4; j++) {
      u8 c = b[j];
      b[j] = (c >> 2) | carry;
      carry = c << 6;
    }
    b[0] |= carry;
    memcpy(pWord, b, 4);
  }
}
}
