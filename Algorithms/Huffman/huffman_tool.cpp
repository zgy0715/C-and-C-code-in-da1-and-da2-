#include "huffman_tool.h"
#include <stdexcept>

std::string trimTrailingCR(std::string str) {
    if (!str.empty() && str.back() == '\r') {
        str.pop_back();
    }
    return str;
}

bool isGBKLeadByte(unsigned char c) {
    return c >= 0x81 && c <= 0xFE;
}

bool isGBKTailByte(unsigned char c) {
    return (c >= 0x40 && c <= 0x7E) || (c >= 0x80 && c <= 0xFE);
}

std::string byteToHexEscape(unsigned char c) {
    std::stringstream ss;
    ss << "\\x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
        << static_cast<int>(c);
    return ss.str();
}

unsigned char hexEscapeToByte(const std::string& esc) {
    if (esc.size() != 4 || esc.substr(0, 2) != "\\x") {
        throw std::runtime_error("Invalid hex escape sequence: " + esc);
    }
    int val;
    std::stringstream ss(esc.substr(2));
    ss >> std::hex >> val;
    return static_cast<unsigned char>(val);
}

size_t char_length(const char* s, const std::string& buffer) {
    unsigned char c = *s;
    size_t offset = s - buffer.c_str();
    if (isGBKLeadByte(c) && offset + 1 < buffer.size()) {
        unsigned char c2 = *(s + 1);
        if (isGBKTailByte(c2)) {
            return 2;
        }
    }
    return 1;
}