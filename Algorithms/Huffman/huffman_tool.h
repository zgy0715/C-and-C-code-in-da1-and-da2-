#pragma once
#include <string>
#include <sstream>
#include <iomanip>

// 去除字符串末尾的\r
std::string trimTrailingCR(std::string str);

// 判断是否为GBK多字节字符（首字节）
bool isGBKLeadByte(unsigned char c);

// 判断是否为GBK多字节字符（尾字节）
bool isGBKTailByte(unsigned char c);

// 将单字节转为十六进制转义字符串（如0xD6→\xD6）
std::string byteToHexEscape(unsigned char c);

// 将十六进制转义字符串转为单字节（如\xD6→0xD6）
unsigned char hexEscapeToByte(const std::string& esc);

// 判断GBK字符长度（返回字节数）
size_t char_length(const char* s, const std::string& buffer);