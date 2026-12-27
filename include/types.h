#pragma once
using u8 = unsigned char;
using s8 = signed char;
using u16 = unsigned short;
using s16 = short;
using u32 = unsigned int;
using s32 = int;
using u64 = unsigned long;
using s64 = long;
using f32 = float;
using f64 = double;

// Inferred macro name; macros leave no trace in the binary.
#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))
