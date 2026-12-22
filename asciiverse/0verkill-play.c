/* 0verkill-play.exe: what asciiverse/0verkill-play does, on Windows.
 *
 * With arguments it starts the client with them (to join another server).
 * Without, it starts a server of its own on the first free port from 6666
 * to 6676, two bots (Brain and Clock) on it, and the client connected to
 * it; when the client ends, so do they. The server and the bots belong to
 * a job object that closes with this program, so they never outlive it.
 * Everything runs in the folder of this program, where the data is. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <wchar.h>

static HANDLE job;

static HANDLE start(const wchar_t *cmd, int hidden)
{
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;
	wchar_t line[1024];

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	wcsncpy(line, cmd, 1023);
	line[1023] = 0;
	if (!CreateProcessW(NULL, line, NULL, NULL, FALSE,
	                    hidden ? CREATE_NO_WINDOW : 0, NULL, NULL, &si, &pi))
		return NULL;
	if (hidden)
		AssignProcessToJobObject(job, pi.hProcess);
	CloseHandle(pi.hThread);
	return pi.hProcess;
}

int wmain(int argc, wchar_t **argv)
{
	wchar_t dir[MAX_PATH], cmd[1024], *slash;
	JOBOBJECT_EXTENDED_LIMIT_INFORMATION lim;
	HANDLE server = NULL, client;
	DWORD code = 1;
	int port, i;

	GetModuleFileNameW(NULL, dir, MAX_PATH);
	slash = wcsrchr(dir, L'\\');
	if (slash)
		*slash = 0;
	SetCurrentDirectoryW(dir);

	if (argc > 1) {
		/* the client with the player's arguments */
		wcscpy(cmd, L"\"0verkill.exe\"");
		for (i = 1; i < argc; i++) {
			wcsncat(cmd, L" \"", 1023 - wcslen(cmd));
			wcsncat(cmd, argv[i], 1023 - wcslen(cmd));
			wcsncat(cmd, L"\"", 1023 - wcslen(cmd));
		}
		client = start(cmd, 0);
		if (!client) {
			fwprintf(stderr, L"0verkill: cannot start 0verkill.exe\n");
			return 1;
		}
		WaitForSingleObject(client, INFINITE);
		GetExitCodeProcess(client, &code);
		return (int)code;
	}

	job = CreateJobObjectW(NULL, NULL);
	ZeroMemory(&lim, sizeof(lim));
	lim.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
	SetInformationJobObject(job, JobObjectExtendedLimitInformation, &lim, sizeof(lim));

	/* a port no other server holds: one that is still running after a
	   second has bound it */
	for (port = 6666; port <= 6676; port++) {
		swprintf(cmd, 1024, L"\"server.exe\" -p %d", port);
		server = start(cmd, 1);
		if (server && WaitForSingleObject(server, 1000) == WAIT_TIMEOUT)
			break;
		if (server)
			CloseHandle(server);
		server = NULL;
	}
	if (!server) {
		fwprintf(stderr, L"0verkill: no free port between 6666 and 6676\n");
		return 1;
	}

	swprintf(cmd, 1024, L"\"bot.exe\" -a 127.0.0.1 -p %d -n Brain", port);
	start(cmd, 1);
	swprintf(cmd, 1024, L"\"bot.exe\" -a 127.0.0.1 -p %d -n Clock", port);
	start(cmd, 1);

	swprintf(cmd, 1024, L"\"0verkill.exe\" -i 127.0.0.1 -p %d", port);
	client = start(cmd, 0);
	if (!client) {
		fwprintf(stderr, L"0verkill: cannot start 0verkill.exe\n");
		return 1;
	}
	WaitForSingleObject(client, INFINITE);
	GetExitCodeProcess(client, &code);
	CloseHandle(job); /* ends the server and the bots */
	return (int)code;
}
