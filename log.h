/* Minimal stand-in logger so cred_patch.c builds on its own.
 * Replace with your project's logger if you have one. */
#pragma once
#include <stdio.h>
#define kz_log(...) do { printf(__VA_ARGS__); printf("\n"); } while (0)
