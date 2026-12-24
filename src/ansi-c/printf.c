#define NANOPRINTF_IMPLEMENTATION
#define NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS        1 // Enable floats (useful!)
#define NANOPRINTF_USE_PRECISION_FORMAT_SPECIFIERS    1 // e.g.: "%.*f" (needed if NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS is enabled)
#define NANOPRINTF_USE_FIELD_WIDTH_FORMAT_SPECIFIERS  1 // e.g.: "%02i", "%08X" (useful!)
#define NANOPRINTF_USE_SMALL_FORMAT_SPECIFIERS        0 // e.g.: "%hd", "%hhd" (just use %i and/or %u for shorts and chars if needed)
#define NANOPRINTF_USE_LARGE_FORMAT_SPECIFIERS        0 // e.g.: "%lld", "%zu" (not needed)
#define NANOPRINTF_USE_BINARY_FORMAT_SPECIFIERS       0 // e.g.: "%b" (binary CAN be useful, maybe we can enable this later, no use for it now)
#define NANOPRINTF_USE_WRITEBACK_FORMAT_SPECIFIERS    0 // e.g.: "%n" (number of characters printed written so far, useless for small homebrew)
#define NANOPRINTF_USE_ALT_FORM_FLAG                  0 // e.g.: "%#x" (very rarely used afaia, not needed)

// uses floats for "%f" (4 bytes) (and related formats), instead of doubles (8 bytes),
// which avoids using those soft-double arithmetic functions which seem to bloat stuff...
// SADLY, there's quite an issue with the way we wanna implement this:
// when using a sprintf, snprintf, vsnprintf..., gcc promotes every float ("%f" and so on) to a double,
// this is part of the standard for variadic arguments and cannot be disabled
// (no, "-msingle-float" doesn't help with variadic args)
// this causes a misalignment issue with those functions whenever this is enabled,
// as nanoprintf will still read it as 4 bytes (float)
// (it doesn't know it has been promoted to a double)
// so, everything just breaks (and most likely, crashes)
//
// anyways, for now, leave it at 0 (please)
#define NANOPRINTF_USE_FLOAT_SINGLE_PRECISION 0

// import nanoprintf
#include "nanoprintf.h"

// npf_vsnprintf -> vsnprintf
int vsnprintf(char * NPF_RESTRICT buffer, size_t bufsz, char const * NPF_RESTRICT format, va_list vlist)
#if NANOPRINTF_USE_FLOAT_SINGLE_PRECISION
  __attribute__((alias("npf_vsnprintf_sp"))); // these wouldn't work correctly for reasons explained above
#else
  __attribute__((alias("npf_vsnprintf")));
#endif

// vsprintf implementation from vsnprintf
int vsprintf(char * NPF_RESTRICT buffer, char const * NPF_RESTRICT format, va_list vlist)
{
  return vsnprintf(buffer, (size_t)-1, format, vlist);
}

// npf_snprintf_ -> snprintf
int snprintf(char * NPF_RESTRICT buffer, size_t bufsz, const char * NPF_RESTRICT format, ...)
#if NANOPRINTF_USE_FLOAT_SINGLE_PRECISION
  __attribute__((alias("npf_snprintf_sp_"))); // these wouldn't work correctly for reasons explained above
#else
  __attribute__((alias("npf_snprintf_")));
#endif
  
// sprintf implementation from vsprintf
int sprintf(char * NPF_RESTRICT buffer, const char * NPF_RESTRICT format, ...)
{
  va_list val;
  va_start(val, format);
  int const rv = vsprintf(buffer, format, val);
  va_end(val);
  return rv;
}