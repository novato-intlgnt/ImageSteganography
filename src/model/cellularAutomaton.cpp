#include "cellularAutomaton.h"
#include <bitset>
#include <omp.h>
#include <tuple>
#include <unordered_map>
#include <vector>

std::tuple<std::vector<int>, int, int> CellularAutomaton::rule30(
    const std::vector<std::vector<std::vector<std::bitset<8>>>> &List_bits) {
  static const std::unordered_map<std::string, char> regla30 = {
      {"111", '0'}, {"110", '0'}, {"101", '0'}, {"100", '0'},
      {"011", '1'}, {"010", '1'}, {"001", '1'}, {"000", '1'}};

  int rows = List_bits.size();
  int cols = List_bits[0].size();
  const int num_rules = rows * cols;
  const int num_rules_8 = (rows * cols) / 2;
  std::srand(std::time(0));

  std::vector<char> List_base;
  std::string num_iterations = "";

  for (int k = 0; k < num_rules_8; k++) {
    int i = rand() % rows;
    int j = rand() % cols;

    for (int b = 0; b < 8; b++) {
      List_base.push_back(List_bits[i][j][0][7 - b] ? '1' : '0');
    }
    if ((k == num_rules_8 - 1) && num_rules_8 % 2 != 0) {
      for (int b = 0; b < 4; b++) {
        char bit = List_bits[i][j][0][7 - b] ? '1' : '0';
        List_base.push_back(bit);
        num_iterations += bit;
      }
    }
  }

  std::bitset<4> iter_bits(num_iterations);
  int base_10_iterations = static_cast<int>(iter_bits.to_ullong());

  std::vector<char> List_base_new(List_base.size());

  for (int step = 0; step < base_10_iterations; step++) {
#pragma omp parallel for
    for (int i = 0; i < List_base.size(); i++) {
      char left = (i > 0) ? List_base[i - 1] : List_base.back();
      char mid = List_base[i];
      char right =
          (i < List_base.size() - 1) ? List_base[i + 1] : List_base.front();
      std::string vecindad = {left, mid, right};
      List_base_new[i] = regla30.at(vecindad);
    }
    List_base = List_base_new;
  }

  std::vector<int> index_encriptation;
  index_encriptation.reserve(num_rules);

  for (int i = 0; i < num_rules; i++) {
    std::string bits = "";
    for (int j = 0; j < 4 && (i * 4 + j) < List_base.size(); j++) {
      bits += List_base[i * 4 + j];
    }
    while (bits.size() < 4)
      bits += '0';
    index_encriptation.push_back(std::bitset<4>(bits).to_ulong() % 16);
  }
  return {index_encriptation, rows, cols};
}

void CellularAutomaton::encryptBlocks(
    std::vector<std::vector<std::vector<std::bitset<8>>>> &List_bits,
    const std::vector<int> &key, const std::string &accion) {

  std::map<char, std::array<bool, 8>> rules = {
      {'a', {1, 1, 1, 1, 0, 0, 0, 0}}, {'c', {1, 0, 1, 0, 1, 0, 1, 0}},
      {'C', {0, 1, 0, 1, 0, 1, 0, 1}}, {'A', {0, 0, 0, 0, 1, 1, 1, 1}},
      {'B', {0, 0, 1, 1, 0, 0, 1, 1}}, {'b', {1, 1, 0, 0, 1, 1, 0, 0}}};

  std::map<int, std::map<std::string, std::string>> rule_comp = {
      {0, {{"E", "AAAaaAaa"}, {"D", "CCccCccC"}}},
      {1, {{"E", "AaaAaaAA"}, {"D", "ccCccCCC"}}},
      {2, {{"E", "aAaaAAAa"}, {"D", "CccCCCcc"}}},
      {3, {{"E", "aaAAAaaA"}, {"D", "cCCCccCc"}}},
      {4, {{"E", "CCcCCccc"}, {"D", "aAAaAAaa"}}},
      {5, {{"E", "ccCCcCCc"}, {"D", "aaaAAaAA"}}},
      {6, {{"E", "CcccCCcC"}, {"D", "AAaaaAAa"}}},
      {7, {{"E", "cCCcccCC"}, {"D", "AaAAaaaA"}}},
      {8, {{"E", "BBbBCaca"}, {"D", "BBbBcAca"}}},
      {9, {{"E", "bcABcABb"}, {"D", "bCaBCaBb"}}},
      {10, {{"E", "CabbBCaB"}, {"D", "cAbbBcAB"}}},
      {11, {{"E", "bBCabbCA"}, {"D", "bBcAbbCA"}}},
      {12, {{"E", "bcACAbbB"}, {"D", "bCaCAbbB"}}},
      {13, {{"E", "bBbcACAb"}, {"D", "bBbCaCAb"}}},
      {14, {{"E", "CABcaBbb"}, {"D", "CABcaBbb"}}},
      {15, {{"E", "BbcAbcAB"}, {"D", "BbCabCaB"}}}};

  int rows = List_bits.size();
  int cols = List_bits[0].size();
  const int NUM_ITERATIONS = 13;

  for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
#pragma omp parallel for collapse(2)
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        for (int k = 0; k < 3; k++) {
          std::bitset<8> original = List_bits[i][j][k];
          std::bitset<8> evolved;

          int count = i * cols + j;
          const std::string &reglas =
              rule_comp.at(key[count % key.size()])[accion];

          for (int b = 0; b < 8; b++) {
            bool left = (b > 0) ? original[b - 1] : original[7];
            bool mid = original[b];
            bool right = (b < 7) ? original[b + 1] : original[0];
            int index = (left << 2) | (mid << 1) | right;
            evolved[b] = rules[reglas[b]][index];
          }

          List_bits[i][j][k] = evolved;
        }
      }
    }
  }
}
