#include <winsock2.h>   
#include <windows.h>    
#include <iphlpapi.h>   
#include <fcntl.h>      
#include <io.h>         
#include <iostream>     

int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);   

    DWORD size = 0;   

    GetExtendedTcpTable(nullptr, &size, FALSE,
        AF_INET, TCP_TABLE_OWNER_PID_ALL, 0);

    std::wcout << L"Table size in bytes: " << size << L'\n';
}