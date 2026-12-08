#ifndef LCS_H
#define LCS_H

#include <string>
#include "utils.h"

Table lcs_build_table(const std::string &a, const std::string &b);

int lcs_length(const std::string &a, const std::string &b);

#endif