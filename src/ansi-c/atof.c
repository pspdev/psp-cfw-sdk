/*
 * Copyright (C) 2014, Galois, Inc.
 * All rights reserved.
 */

extern int isdigit(int ch);

// Taken from https://github.com/GaloisInc/minlibc/blob/master/atof.c
// Adapted to libansic
double atof(const char *s)
{
  	// This function stolen from either Rolf Neugebauer or Andrew Tolmach.
  	// Probably Rolf.
  	double a = 0.0;
  	int e = 0;
  	int c;
  	signed char initial_sign = 1;

  	c = *s++;

  	// Ignore initial whitespace
  	while (c == ' ' || (c >= '\t' && c <= '\r'))
    	c = *s++;

  	// Handle initial sign
  	if (c == '-')
  	{
    	initial_sign = -1;
    	c = *s++;
  	} else if (c == '+')
  	{
    	c = *s++;
  	}

	// Get digits before '.'
  	while (isdigit(c)) {
    	a = a*10.0 + (c - '0');
    	c = *s++;
  	}

  	if (c == '.') {
  	  	c = *s++;
  	  	while (isdigit(c)) {
  	  	  	a = a*10.0 + (c - '0');
  	  	  	e = e-1;
  	  	  	c = *s++;
  	  	}
  	}

  	if (c == 'e' || c == 'E') {
  	  	signed char sign = 1;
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
  	  	a *= 10.0;
  	  	e--;
  	}

  	while (e < 0) {
  	  	a *= 0.1;
  	  	e++;
  	}

  	return initial_sign * a;
}
