#include <math.h>
#include <stdarg.h>

#include "ssd/ssd_debug.h"
#include "ssd/ssd_text.h"
#include "types.h"

namespace ssd {

// Inferred role: powers of ten from 1 to 10^9 (index 0 is never read), the divisors of the 32-bit decimal conversion; original name
// unknown. Game address 0x7100f86274.
static const u32 TEXT_UNKNOWN_1[] = {0, 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};

// The integer writers below take the width and the pad character of a conversion: with a width the pad is ' ' unless one is given
// and the digits fill the width, without one only the significant digits are written. They return the terminating 0 they write.

// Inferred role: writes a 64-bit decimal number; original name unknown.
template <typename T, typename V> static inline T *unknown001(T *buffer, V value, int width, int pad) {
  pad = pad == 0 && width != 0 ? ' ' : pad;
  int digits = width == 0 ? 20 : width;
  pad = width == 0 ? 0 : pad;
  if (value < 0) {
    *buffer++ = '-';
    value = -value;
  }
  int i = digits;
  bool started = false;
  while (i != 0) {
    --i;
    s64 divisor = static_cast<s64>(pow(10.0, i));
    V digit = value / divisor;
    started |= i == 0 || digit != 0;
    if (started) {
      *buffer++ = static_cast<T>(digit + '0');
    } else if (pad != 0) {
      *buffer++ = static_cast<T>(pad);
    }
    value -= digit * divisor;
  }
  *buffer = 0;
  return buffer;
}

// Inferred role: reads the signs and digits of a number at `text`, leaves `text` behind them and counts the digits; original name
// unknown.
template <typename V, typename T> static inline V unknown002(const T *&text, int &count) {
  if (!*text) {
    return 0;
  }
  int digits = 0;
  int negative = 0;
  V number = 0;
  do {
    if (*text == '+' || *text == '-') {
      negative ^= *text == '-';
      ++text;
      continue;
    }
    for (;; ++text) {
      if (*text < '0' || *text > '9') {
        break;
      }
      number = number * 10 + (*text - '0');
      digits++;
    }
    break;
  } while (*text);
  count = digits;
  return (negative & 1) ? -number : number;
}

// Inferred role: writes a 32-bit decimal number; original name unknown.
template <typename T, typename V> static inline T *unknown003(T *buffer, V value, int width, int pad) {
  pad = pad == 0 && width != 0 ? ' ' : pad;
  int digits = width == 0 ? 10 : width;
  pad = width == 0 ? 0 : pad;
  const u32 *divisor = &TEXT_UNKNOWN_1[digits];
  if (value < 0) {
    *buffer++ = '-';
    value = -value;
  }
  int i = digits;
  bool started = false;
  while (i != 0) {
    --i;
    u32 digit = value / *divisor;
    started |= i == 0 || digit != 0;
    if (started) {
      *buffer++ = static_cast<T>(digit + '0');
    } else if (pad != 0) {
      *buffer++ = static_cast<T>(pad);
    }
    value -= *divisor-- * digit;
  }
  *buffer = 0;
  return buffer;
}

// Inferred role: writes a binary number; original name unknown.
template <typename T> static inline T *unknown004(T *buffer, u64 value, int width, int pad) {
  pad = pad == 0 && width != 0 ? ' ' : pad;
  int digits = width == 0 ? 8 : width;
  pad = width == 0 ? 0 : pad;
  int i = digits;
  u32 started = 0;
  while (i != 0) {
    u32 digit = (value >> --i) & 1;
    started |= i == 0;
    started |= digit;
    if (started) {
      *buffer++ = static_cast<T>(digit + '0');
    } else if (pad != 0) {
      *buffer++ = static_cast<T>(pad);
    }
  }
  *buffer = 0;
  return buffer;
}

// Inferred role: writes an octal number; original name unknown.
template <typename T> static inline T *unknown005(T *buffer, u64 value, int width, int pad) {
  pad = pad == 0 && width != 0 ? ' ' : pad;
  int digits = width == 0 ? 10 : width;
  pad = width == 0 ? 0 : pad;
  int i = digits;
  u32 started = 0;
  while (i != 0) {
    u32 digit = (value >> (--i * 3)) & 7;
    started |= i == 0;
    started |= digit;
    if (started) {
      *buffer++ = static_cast<T>(digit + '0');
    } else if (pad != 0) {
      *buffer++ = static_cast<T>(pad);
    }
  }
  *buffer = 0;
  return buffer;
}

// Inferred role: writes a hexadecimal number with the digits of `table`; original name unknown.
template <typename T, typename V> static inline T *unknown006(T *buffer, V value, int width, int pad, const T *table) {
  pad = pad == 0 && width != 0 ? ' ' : pad;
  int digits = width == 0 ? static_cast<int>(sizeof(V) * 2) : width;
  pad = width == 0 ? 0 : pad;
  int i = digits;
  u32 started = 0;
  while (i != 0) {
    u32 digit = (value >> (--i * 4)) & 0xf;
    started |= i == 0;
    started |= digit;
    if (started) {
      *buffer++ = table[digit];
    } else if (pad != 0) {
      *buffer++ = static_cast<T>(pad);
    }
  }
  *buffer = 0;
  return buffer;
}

// Inferred role: writes the `count` low characters packed into `value`, the highest first and a ' ' for each 0 (the 'c' and 'C'
// conversions); original name unknown.
template <typename T> static inline void unknown007(T *&buffer, u64 value, int count) {
  int i = count;
  do {
    // The counter is decremented between the read and the store: with `--i` in the loop condition the pointer of the unrolled
    // loop is advanced before the first store.
    T c = static_cast<T>(value >> ((i - 1) * 8));
    --i;
    *buffer++ = c == 0 ? ' ' : c;
  } while (i != 0);
}

// Inferred role: the text written for a null pointer, per character type; original name unknown.
static inline const char *unknown008(const char *) { return "(null)"; }
static inline const char16_t *unknown008(const char16_t *) { return u"(null)"; }

// Inferred role: the encoding of TextRef::GetText that gives a character type; original name unknown.
static inline TextEncodeType unknown009(const char *) { return TEXT_ENCODE_UTF8; }
static inline TextEncodeType unknown009(const char16_t *) { return TEXT_ENCODE_UTF16; }

int ParseValue(const char16_t *text, long long *value) {
  int count = 0;
  *value = unknown002<long long>(text, count);
  return 0;
}

int ParseValue(const char16_t *text, int *value) {
  int count = 0;
  *value = unknown002<long long>(text, count);
  return 0;
}

int ParseValue(const char16_t *text, unsigned int *value) {
  int count = 0;
  *value = unknown002<long long>(text, count);
  return 0;
}

int ParseValue(const char16_t *text, double *value) {
  int count = 0;
  double number = unknown002<long long>(text, count);
  double fraction = 0.0;
  if (*text == '.') {
    ++text;
    int digits = 0;
    double decimals = unknown002<long long>(text, digits);
    fraction = decimals * pow(10.0, -digits);
  }
  *value = number + fraction;
  return 0;
}

int ParseValue(const char16_t *text, float *value) {
  int count = 0;
  double number = unknown002<long long>(text, count);
  double fraction = 0.0;
  if (*text == '.') {
    ++text;
    int digits = 0;
    double decimals = unknown002<long long>(text, digits);
    fraction = decimals * pow(10.0, -digits);
  }
  *value = number + fraction;
  return 0;
}

// Writes a double as text: a sign, the integer part with `width` digits (20 when width is 0; padded with the pad character, ' ' by
// default, or cut to its significant digits when pad is 0) and, when precision is not 0, '.' and the fraction scaled by
// pow(10, precision) with '0' padding.
template <typename T> T *ToDoubleText(T *buffer, double value, int width, int precision, int pad) {
  if (value < 0.0) {
    value = -value;
    *buffer++ = '-';
  }
  s64 integer = static_cast<s64>(value);
  buffer = unknown001(buffer, integer, width, pad);
  if (precision != 0) {
    double fraction = value - integer;
    s64 scaled = static_cast<s64>(fraction * pow(10.0, precision) + 0.5);
    *buffer++ = '.';
    buffer = unknown001(buffer, scaled, precision, '0');
  }
  *buffer = 0;
  return buffer;
}

// Inferred role: names of the size units B, K, M, G, T, P, E, Z, Y, one table per character type (no terminating 0); original name
// unknown. Game addresses 0x7100f862a0 (char) and 0x7100f862ea (char16_t).
template <typename T> static const T TEXT_UNKNOWN_2[] = {'B', 'K', 'M', 'G', 'T', 'P', 'E', 'Z', 'Y'};

// Inferred role: writes a size in bytes as text (the 'h' conversion of vsprintf_impl): an integer up to 1024, otherwise the size
// divided by 1024 until it is at most 1024, written by ToDoubleText with three decimals, cut to three significant digits, and
// the unit name. Original name unknown.
template <typename T> T *ToSizeText(T *buffer, long long size) {
  if (size <= 1024) {
    return unknown003(buffer, static_cast<int>(size), 0, 0);
  }
  double value = size;
  int unit = 0;
  do {
    value /= 1024.0;
    unit++;
  } while (value > 1024.0);
  ToDoubleText(buffer, value, 0, 3, 0);
  // Keeps the first four characters of the text when the '.' is among them (it ends at the end of the text if that is shorter),
  // otherwise cuts the text at the '.'; a '.' that ends the kept text is dropped.
  int i = 0;
  T *p = buffer;
  for (; *p != 0; p++, i++) {
    if (*p == '.') {
      if (i <= 3) {
        int j = i + 1;
        T c;
        // `while (c)` with `j++ > 3` keeps the character read (`ldrh w9, [x19, #0x2]!`) before the position test, as in the game;
        // with `while (c != 0)` the compiler reads it after the test and folds the `i <= 3` guard into it (15 differing lines in the
        // char instance, 14 in the char16_t instance).
        do {
          c = *++p;
          if (j++ > 3) {
            break;
          }
        } while (c);
      }
      if (p[-1] == '.') {
        p--;
      }
      break;
    }
  }
  *p = TEXT_UNKNOWN_2<T>[unit];
  *++p = 0;
  return p;
}

// Inferred role: the upper and lower case hexadecimal digits, per character type; original name unknown. Game addresses
// 0x7100f75350 and 0x7100f75360 (char).
template <typename T> static const T TEXT_UNKNOWN_3[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
template <typename T> static const T TEXT_UNKNOWN_4[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};

// The '%' conversions: an optional pad character, width and precision (both may carry signs) and an 'l' for 64-bit values.
template <typename T> T *vsprintf_impl(T *buffer, unsigned long size, const T *format, va_list args) {
  T converted[256];
  for (;;) {
    T c = *format++;
    switch (c) {
    case '\0':
      *buffer = 0;
      return buffer;
    case '\r':
      if (*format == '\n') {
        format++;
      }
      *buffer++ = '\n';
      break;
    case '\n':
      *buffer++ = '\n';
      break;
    case '%': {
      if (*format == '%') {
        *buffer++ = '%';
        format++;
        break;
      }
      if (*format == '\0') {
        *buffer = 0;
        return buffer;
      }
      int width = 0;
      int precision = 6;
      int pad = 0;
      if (*format <= '@') {
        if (!((*format >= '1' && *format <= '9') || *format == '.')) {
          pad = *format++;
        }
        int count = 0;
        width = unknown002<int>(format, count);
        if (*format == '.') {
          format++;
          precision = unknown002<int>(format, count);
          if (precision != 0) {
            width = width - 1 - precision;
            if (width < 0) {
              width = 0;
            }
          }
        }
      }
      c = *format;
      bool isLong = false;
      if (c == 'l') {
        isLong = true;
        c = *++format;
      }
      format++;
      switch (c) {
      case 'B':
      case 'b':
        if (isLong) {
          buffer = unknown004(buffer, va_arg(args, u64), width, pad);
        } else {
          buffer = unknown004(buffer, va_arg(args, u32), width, pad);
        }
        break;
      case 'O':
      case 'o':
        if (isLong) {
          buffer = unknown005(buffer, va_arg(args, u64), width, pad);
        } else {
          buffer = unknown005(buffer, va_arg(args, u32), width, pad);
        }
        break;
      case 'd':
      case 'i':
        if (isLong) {
          buffer = unknown001(buffer, va_arg(args, s64), width, pad);
        } else {
          buffer = unknown003(buffer, va_arg(args, int), width, pad);
        }
        break;
      case '@': {
        const TextRef *text = va_arg(args, const TextRef *);
        const T *string = unknown008(format);
        if (text != nullptr) {
          text->GetText(converted, 256, unknown009(format));
          string = converted;
        }
        while (*string != 0) {
          *buffer++ = *string++;
        }
        break;
      }
      case 'c':
        unknown007(buffer, va_arg(args, u64), width == 0 ? 1 : width);
        break;
      case 'C':
        unknown007(buffer, va_arg(args, u64), width == 0 ? 4 : width);
        break;
      case 'X':
        if (isLong) {
          buffer = unknown006(buffer, va_arg(args, u64), width, pad, TEXT_UNKNOWN_3<T>);
        } else {
          buffer = unknown006(buffer, va_arg(args, u32), width, pad, TEXT_UNKNOWN_3<T>);
        }
        break;
      case 'f':
        buffer = ToDoubleText(buffer, va_arg(args, double), width, precision, pad);
        break;
      case 'h':
        buffer = ToSizeText(buffer, va_arg(args, long long));
        break;
      case 'm': {
        // A time in milliseconds as minutes, seconds and milliseconds.
        u32 time = va_arg(args, u32);
        buffer = unknown003(buffer, time / 60000, width, 0);
        *buffer++ = ':';
        buffer = unknown003(buffer, time / 1000 % 60, 2, ' ');
        *buffer++ = '.';
        buffer = unknown003(buffer, time % 1000, 3, '0');
        break;
      }
      case 's': {
        const T *string = va_arg(args, const T *);
        if (string == nullptr) {
          string = unknown008(format);
        }
        if (width == 0) {
          while (*string != 0) {
            *buffer++ = *string++;
          }
        } else {
          int i;
          for (i = width; i != 0; i--) {
            if (*string == 0) {
              break;
            }
            *buffer++ = *string++;
          }
          while (i != 0) {
            *buffer++ = ' ';
            i--;
          }
        }
        break;
      }
      case 'u':
        if (isLong) {
          buffer = unknown001(buffer, va_arg(args, u64), width, pad);
        } else {
          buffer = unknown003(buffer, va_arg(args, u32), width, pad);
        }
        break;
      case 'x':
        if (isLong) {
          buffer = unknown006(buffer, va_arg(args, u64), width, pad, TEXT_UNKNOWN_4<T>);
        } else {
          buffer = unknown006(buffer, va_arg(args, u32), width, pad, TEXT_UNKNOWN_4<T>);
        }
        break;
      }
      break;
    }
    default:
      *buffer++ = c;
      break;
    }
  }
}

void printf(const char *format, ...) {
  va_list args;
  va_start(args, format);
  char text[256];
  vsprintf(text, sizeof(text), format, args);
  va_end(args);
  char16_t wide[256];
  SjisToUTF16(text, wide, 256);
  Debug::log_.m_messageMethod(static_cast<LogMessage::Type>(0), wide);
}

int vsprintf(char *buffer, unsigned long size, const char *format, va_list args) { return vsprintf_impl<char>(buffer, size, format, args) - buffer; }

void printf(const char16_t *format, ...) {
  va_list args;
  va_start(args, format);
  char16_t text[256];
  vsprintf(text, 512, format, args);
  va_end(args);
  Debug::log_.m_messageMethod(static_cast<LogMessage::Type>(0), text);
}

unsigned long vsprintf(char16_t *buffer, unsigned long size, const char16_t *format, va_list args) {
  return (reinterpret_cast<unsigned long>(vsprintf_impl<char16_t>(buffer, size, format, args)) - reinterpret_cast<unsigned long>(buffer)) / sizeof(char16_t);
}

int sprintf(char *buffer, unsigned long size, const char *format, ...) {
  va_list args;
  va_start(args, format);
  char *end = vsprintf_impl<char>(buffer, size, format, args);
  va_end(args);
  return end - buffer;
}

unsigned long sprintf(char16_t *buffer, unsigned long size, const char16_t *format, ...) {
  va_list args;
  va_start(args, format);
  char16_t *end = vsprintf_impl<char16_t>(buffer, size, format, args);
  va_end(args);
  return (reinterpret_cast<unsigned long>(end) - reinterpret_cast<unsigned long>(buffer)) / sizeof(char16_t);
}

template char *vsprintf_impl<char>(char *, unsigned long, const char *, va_list);
template char16_t *vsprintf_impl<char16_t>(char16_t *, unsigned long, const char16_t *, va_list);
template char *ToDoubleText<char>(char *, double, int, int, int);
template char *ToSizeText<char>(char *, long long);
template char16_t *ToDoubleText<char16_t>(char16_t *, double, int, int, int);
template char16_t *ToSizeText<char16_t>(char16_t *, long long);

} // namespace ssd
