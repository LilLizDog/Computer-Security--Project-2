#include "DES.h"
#include <bitset>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// The blocks have been padded and are already a vector of 64-bit binary strings
// The key and IV are also 64-bit binary strings

string CBC_encryption(vector<string> blocks, string key, string IV) {
  string encrypted = "";
  if (IV.size() != 64) {
    cerr << "CBC_encryption error: IV must be 64 bits.\n";
    return "";
  }
  vector<string> keys = key_gen(key);
  string prev = IV;
  for (size_t i = 0; i < blocks.size(); i++) {
    if (blocks[i].size() != 64) {
      cerr << "CBC_encryption error: block " << i << " is not 64 bits.\n";
      return "";
    }
    string xored = XOR(blocks[i], prev, 64);
    string ci = encryption(xored, keys);
    encrypted += ci;
    prev = ci;
  }
  return encrypted;
}

string CBC_decryption(vector<string> blocks, string key, string IV) {
  string decrypted = "";
  if (IV.size() != 64) {
    cerr << "CBC_decryption error: IV must be 64 bits.\n";
    return "";
  }
  vector<string> keys = key_gen(key);
  string prev = IV;
  for (size_t i = 0; i < blocks.size(); i++) {
    if (blocks[i].size() != 64) {
      cerr << "CBC_decryption error: block " << i << " is not 64 bits.\n";
      return "";
    }
    string di = decryption(blocks[i], keys);
    string pi = XOR(di, prev, 64);
    decrypted += pi;
    prev = blocks[i];
  }
  return decrypted;
}