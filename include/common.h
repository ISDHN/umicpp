#ifndef __COMMON_H__
#define __COMMON_H__

#include <htslib/sam.h>
#include <string>
#include <iostream>
#include <vector>
#include <assert.h>
#include <fstream>

constexpr int CHUNK_SIZE = 64;

constexpr int ENCODING_DIST = 2;
constexpr int ENCODING_LENGTH = 3;
constexpr char ALPHABET[] = "ATCGN";
constexpr int UNDETERMINED = 0b100;
constexpr char UNDETERMINED_CHAR = 'N';
constexpr int ANY = 0b111;

constexpr int HASH_CONST = 31;

int ENCODING_MAP(char c);
int ENCODING_IDX(int i);

int bam_cliplen(const bam1_t *b, bool strand);

#endif