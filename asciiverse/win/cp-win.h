/* Asciiverse, Windows only: included before every source file (-include).
 * The game reads data/ in the folder it runs in and saves under
 * $XDG_DATA_HOME/cursed-platformer; on Unix the start script runs it from
 * the right folder. Windows starts cursed-platformer.exe directly, so before
 * main() this moves into the folder holding the program (and data/), and
 * points XDG_DATA_HOME at %APPDATA% when it is not set, which keeps the save
 * in %APPDATA%\cursed-platformer. mkdir() takes Unix's mode argument. */
#ifndef AV_CP_WIN_H
#define AV_CP_WIN_H
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static void av_win_start(void) __attribute__((constructor));
static void av_win_start(void)
{
	char dir[MAX_PATH], *slash;
	DWORD n = GetModuleFileNameA(NULL, dir, sizeof dir);
	const char *appdata;

	if (n > 0 && n < sizeof dir && (slash = strrchr(dir, '\\')) != NULL) {
		*slash = 0;
		_chdir(dir);
	}
	appdata = getenv("APPDATA");
	if (appdata && appdata[0] && !getenv("XDG_DATA_HOME"))
		_putenv_s("XDG_DATA_HOME", appdata);
}

#define mkdir(path, mode) _mkdir(path)
#endif
