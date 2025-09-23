#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <stdio.h>
#include<iostream>
#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <wchar.h>
#include <locale.h>
#include <fcntl.h>
#include <io.h>
#include <windows.h>
#include<bits/stdc++.h>
#define wstringset setlocale(LC_ALL, "zh-CN.UTF-8"),_setmode(_fileno(stdout), _O_U16TEXT),_setmode(_fileno(stderr), _O_U16TEXT);
namespace fs=std::filesystem;
class ChineseFileReader {
public:
    static std::wstring readChineseFile(const char* filePath) {
        // 将char*路径转换为宽字符路径
        wchar_t widePath[MAX_PATH];
        int pathLen = MultiByteToWideChar(CP_UTF8, 0, filePath, -1, widePath, MAX_PATH);
        if (pathLen == 0) {
            return L"路径转换失败";
        }

        // 使用Windows API读取文件
        HANDLE hFile = CreateFileW(widePath, GENERIC_READ, FILE_SHARE_READ,
                                  NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE) {
            return L"无法打开文件";
        }

        // 3. 获取文件大小
        DWORD fileSize = GetFileSize(hFile, NULL);
        if (fileSize == INVALID_FILE_SIZE) {
            CloseHandle(hFile);
            return L"获取文件大小失败";
        }

        // 4. 读取文件内容到缓冲区
        std::vector<char> buffer(fileSize + 3);
        DWORD bytesRead;
        if (!ReadFile(hFile, buffer.data(), fileSize, &bytesRead, NULL)) {
            CloseHandle(hFile);
            return L"读取文件失败";
        }
        CloseHandle(hFile);

        // 5. 检测编码并转换为宽字符串
        return convertToWideString(buffer.data(), fileSize);
    }

private:
    static std::wstring convertToWideString(const char* data, DWORD size) {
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
class FileWriter {
    public:
    static void writeFile(const char* filePath,const double ans) {
        std::string path = filePath;
        try {
            fs::create_directories(fs::path(path).parent_path());
            std::ofstream outFile(path);
            if (!outFile.is_open()) {
                std::cout << "文件打开失败！" << std::endl;
                return;
            }
            outFile<<std::setprecision(2)<<ans<<"%"<<std::endl;
            outFile << std::defaultfloat;  // 恢复默认
            outFile.close();

        } catch (const std::exception& ex) {
            std::cout << "错误: " << ex.what() << std::endl;
        }
    }
};
class solution {
    public:
        static int getlca(std::wstring s1,std::wstring s2)//计算两字符串最长公共子序列长度
        {
            std::vector<std::vector<int>> dp(s1.length()+1, std::vector<int>(s2.length()+1, 0));//使用vector创建二维数组
            for(int i=1;i<=s1.length();i++)
                for(int j=1;j<=s2.length();j++)//dp过程
               {
                   if(s1[i-1]==s2[j-1]){
                      dp[i][j]=dp[i-1][j-1]+1;
                    }
                   else if(dp[i-1][j] > dp[i][j-1])
                       dp[i][j] = dp[i-1][j];
                   else
                       dp[i][j] = dp[i][j-1];
               }
            return dp[s1.length()][s2.length()];
        }
};
int main(int argc, char* argv[]) {
    wstringset
    std::wstring pp=L"广东";//ceshi
    if (argc!=4) {//检查命令行是否符合要求
        std::wcout<<argc<<" "<<"error"<<std::endl;
        return -1;
    }
    std::wstring orig_file=ChineseFileReader::readChineseFile(argv[1]);
    std::wstring plag_file=ChineseFileReader::readChineseFile(argv[2]);
    if (orig_file.length()==0||plag_file.length()==0) {
        return -1;
    }
    int Lcs=solution::getlca(orig_file,plag_file);
    // std::wcout << Lcs << std::endl;
    double ans=(double)Lcs/double(orig_file.length())*100;
    FileWriter::writeFile(argv[3],ans);
    return 0;
}