#include <windows.h>

#include <iostream>
#include <string>

#define CLIENT_1 1
#define CLIENT_2 2
#define CLIENT_INVALID 0xff

#define PIPE_ID L"\\\\.\\pipe\\pipe_lab7"

struct Data
{
	int client_number;

	union
	{
		struct
		{
			int sm_digitizer;
			int sm_mousewheelpresent;
			int dc_logpixelsx;
		} c1;
		struct
		{
			int sm_cxframe;
			int sm_cxmaxtrack;
			int dc_logpixelsy;
		} c2;
	};
};

int server_routine()
{
	HANDLE pipe = CreateNamedPipe(PIPE_ID, PIPE_ACCESS_DUPLEX, PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT, PIPE_UNLIMITED_INSTANCES, 0, 512, 5000, NULL);

	std::cout << "Opened the pipe, waiting for clients" << std::endl;

	while (true)
	{
		ConnectNamedPipe(pipe, NULL);

		std::cout << "A client has connected" << std::endl;

		Data data;
		size_t bytes_read = 0;
		bool result = ReadFile(pipe, &data, sizeof(Data), (LPDWORD)&bytes_read, NULL);
		if (result && (bytes_read == sizeof(Data)))
		{
			std::cout << "========================" << std::endl;
			switch (data.client_number)
			{
			case CLIENT_1:
				std::cout << "Client 1 data:" << std::endl;
				std::cout << "SM_DIGITIZER: " << data.c1.sm_digitizer << std::endl;
				std::cout << "SM_MOUSEWHEELPRESENT: " << data.c1.sm_mousewheelpresent << std::endl;
				std::cout << "DC_LOGPIXELSX: " << data.c1.dc_logpixelsx << std::endl;
				break;
			case CLIENT_2:
				std::cout << "Client 2 data:" << std::endl;
				std::cout << "SM_CXFRAME: " << data.c2.sm_cxframe << std::endl;
				std::cout << "SM_CXMAXTRACK: " << data.c2.sm_cxmaxtrack << std::endl;
				std::cout << "DC_LOGPIXELSY: " << data.c2.dc_logpixelsy << std::endl;
				break;
			default:
				std::cout << "Invalid data" << std::endl;
				break;
			}
			std::cout << "========================" << std::endl;
		}
		else
		{
			std::cout << "Didn't receive enough bytes" << std::endl;
		}

		DisconnectNamedPipe(pipe);
	}

	CloseHandle(pipe);

	return 0;
}

int client1_routine(HANDLE pipe)
{
	HWND hwnd = GetConsoleWindow();
	HDC hdc = GetDC(hwnd);

	Data data = { 0 };
	data.client_number = CLIENT_1;
	data.c1.sm_digitizer = GetSystemMetrics(SM_DIGITIZER);
	data.c1.sm_mousewheelpresent = GetSystemMetrics(SM_MOUSEWHEELPRESENT);
	data.c1.dc_logpixelsx = GetDeviceCaps(hdc, LOGPIXELSX);

	std::cout << "SM_DIGITIZER: " << data.c1.sm_digitizer << std::endl;
	std::cout << "SM_MOUSEWHEELPRESENT: " << data.c1.sm_mousewheelpresent << std::endl;
	std::cout << "DC_LOGPIXELSX: " << data.c1.dc_logpixelsx << std::endl;

	bool result = WriteFile(pipe, &data, sizeof(Data), NULL, NULL);

	if (!result)
	{
		std::cout << "Couldn't write to the pipe" << std::endl;
		return 1;
	}
	else
	{
		return 0;
	}
}

int client2_routine(HANDLE pipe)
{
	HWND hwnd = GetConsoleWindow();
	HDC hdc = GetDC(hwnd);

	Data data = { 0 };
	data.client_number = CLIENT_2;
	data.c2.sm_cxframe = GetSystemMetrics(SM_CXFRAME);
	data.c2.sm_cxmaxtrack = GetSystemMetrics(SM_CXMAXTRACK);
	data.c2.dc_logpixelsy = GetDeviceCaps(hdc, LOGPIXELSY);

	std::cout << "SM_CXFRAME: " << data.c2.sm_cxframe << std::endl;
	std::cout << "SM_CXMAXTRACK: " << data.c2.sm_cxmaxtrack << std::endl;
	std::cout << "DC_LOGPIXELSY: " << data.c2.dc_logpixelsy << std::endl;

	bool result = WriteFile(pipe, &data, sizeof(Data), NULL, NULL);

	if (!result)
	{
		std::cout << "Couldn't write to the pipe" << std::endl;
		return 1;
	}
	else
	{
		return 0;
	}
}

int client_routine(int client_number)
{
	HANDLE pipe = CreateFile(PIPE_ID, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	int result;

	switch (client_number)
	{
	case CLIENT_1:
		result = client1_routine(pipe);
		break;
	case CLIENT_2:
		result = client2_routine(pipe);
		break;
	default:
		break;
	}

	return result;
}

int main()
{
	std::cout << "Insert 's' to start a server, insert 1-2 to start the corresponding client" << std::endl;

	std::string input;
	std::getline(std::cin, input);

	int result;

	if (input == "s")
	{
		result = server_routine();
	}
	else if (input == "1")
	{
		result = client_routine(CLIENT_1);
	}
	else if (input == "2")
	{
		result = client_routine(CLIENT_2);
	}
	else
	{
		std::cout << "Unknown operation!" << std::endl;
		result = 1;
	}

	if (result)
	{
		std::cout << "An error has occurred. Error code: " << result << std::endl;
	}

	std::cout << "Press any key to exit" << std::endl;
	getchar();

	return result;
}