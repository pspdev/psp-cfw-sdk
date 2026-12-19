/* 
 * Copyright (C) 2014, Galois, Inc.
 * All rights reserved.
 */
#define isdigit(c) (c >= '0' && c <= '9')

/* Taken from https://github.com/GaloisInc/minlibc/blob/master/atof.c */
float atof(const char *s)
{
  // This function stolen from either Rolf Neugebauer or Andrew Tolmach. 
  // Probably Rolf.
  float a = 0.0f;
  int e = 0;
  int c;
  int initial_sign = 1;

  /* Handle initial sign */
  c = *s++;
  if (c == '-')
  {
    initial_sign = -1;
    c = *s++;
  } else if (c == '+')
  {
    c = *s++;
  }

  while (isdigit(c)) {
    a = a*10.0f + (c - '0');
    c = *s++;
  }

  if (c == '.') {
    c = *s++;
    while (isdigit(c)) {
      a = a*10.0f + (c - '0');
      e = e-1;
      c = *s++;
    }
  }

  if (c == 'e' || c == 'E') {
    int sign = 1;
    int i = 0;
    c = *s++;
    if (c == '+')
      c = *s++;
    else if (c == '-') {
      c = *s++;
      sign = -1;
    }
    while (isdigit(c)) {
      i = i*10 + (c - '0');
      c = *s++;
    }
    e += i*sign;
  }

  while (e > 0) {
    a *= 10.0f;
    e--;
  }
  while (e < 0) {
    a *= 0.1f;
    e++;
  }

  return initial_sign * a;
}
