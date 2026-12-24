#include <winsock2.h>
#include <WS2tcpip.h>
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

    if (result != NO_ERROR){
        std::wcout << L"Failed to retrieve TCP table. Error code: " << result << std::endl;
        return 1;
    }
     
	const auto* table = reinterpret_cast<const MIB_TCPTABLE_OWNER_PID*>(buffer.data());
    std::wcout << L"Connections: " << table->dwNumEntries << L'\n';

    for (DWORD i = 0; i < table->dwNumEntries; ++i){
		const MIB_TCPROW_OWNER_PID& row = table->table[i];

		if (row.dwState != MIB_TCP_STATE_ESTAB) {
			continue; 
		}

        IN_ADDR address{};
		address.S_un.S_addr = row.dwRemoteAddr;

        wchar_t ip[INET_ADDRSTRLEN]{};
        InetNtopW(AF_INET, &address, ip, INET_ADDRSTRLEN);

		const u_short port = ntohs(static_cast<u_short>(row.dwRemotePort));

        std::wcout << ip << L':' << port << L"  PID " << row.dwOwningPid << L'\n';

    }
}