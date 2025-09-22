#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>
#include <fcntl.h>
#include <io.h>
#include<bits/stdc++.h>
#define wstringset setlocale(LC_ALL, "zh-CN.UTF-8"),_setmode(_fileno(stdout), _O_U16TEXT),_setmode(_fileno(stderr), _O_U16TEXT);//中文显示支持
class ChineseFileReader {
public:
    static std::wstring readChineseFile(const char* filePath) {
        // 将char*路径转换为宽字符路径
        wchar_t widePath[MAX_PATH];
        int pathLen = MultiByteToWideChar(CP_UTF8, 0, filePath, -1, widePath, MAX_PATH);
        if (pathLen == 0) {
            return L"路径转换失败";
        }

        // Windows API读取文件
        HANDLE hFile = CreateFileW(widePath, GENERIC_READ, FILE_SHARE_READ,
                                  NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE) {
            return L"无法打开文件";
        }

        // 获取文件大小
        DWORD fileSize = GetFileSize(hFile, NULL);
        if (fileSize == INVALID_FILE_SIZE) {
            CloseHandle(hFile);
            return L"获取文件大小失败";
        }

        // 读取文件内容到缓冲区
        std::vector<char> buffer(fileSize + 3);
        DWORD bytesRead;
        if (!ReadFile(hFile, buffer.data(), fileSize, &bytesRead, NULL)) {
            CloseHandle(hFile);
            return L"读取文件失败";
        }
        CloseHandle(hFile);

        // 转换为宽字符串
        return convertToWideString(buffer.data(), fileSize);
    }

private:
    static std::wstring convertToWideString(const char* data, DWORD size) {//中文路径转换
        // 尝试UTF-8编码
        int wideSize = MultiByteToWideChar(CP_UTF8, 0, data, size, NULL, 0);
        if (wideSize > 0) {
            std::wstring result(wideSize, L'\0');
            MultiByteToWideChar(CP_UTF8, 0, data, size, &result[0], wideSize);
            return result;
        }
        return L"编码转换失败";
    }
};
int main() {

}