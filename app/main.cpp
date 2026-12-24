#include <winsock2.h>
#include <windows.h>
#include <iphlpapi.h>
#include <fcntl.h>
#include <io.h>
#include <iostream>
#include <vector>


int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);   

    DWORD size = 0;   

    GetExtendedTcpTable(nullptr, &size, FALSE,
        AF_INET, TCP_TABLE_OWNER_PID_ALL, 0);

	std::vector<unsigned char> buffer;
	DWORD result = ERROR_INSUFFICIENT_BUFFER;

    while (result == ERROR_INSUFFICIENT_BUFFER) {
        buffer.resize(size);
        result = GetExtendedTcpTable( buffer.data(), &size, FALSE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0 );
    }

    if (result != NO_ERROR) {
        std::wcout << L"Failed to retrieve TCP table. Error code: " << result << std::endl;
        return 1;
    }
     
	const auto* table = reinterpret_cast<const MIB_TCPTABLE_OWNER_PID*>(buffer.data());
    std::wcout << L"Connections: " << table->dwNumEntries << L'\n';
}