/* Copied from glibc-2.42 to Scratchbox 2,
 * from glibc's sysdeps/gnu/glob64.c.

 SPDX-FileCopyrightText: Copyright (C) 1991-2025 Free Software Foundation, Inc.

 SPDX-License-Identifier: LGPL-2.1-or-later WITH GCC-exception-2.0
*/

#include <dirent.h>
#ifdef __APPLE__
/* the vendored glob.h (sb2_mac_glob.h, included by glob.c) is used
 * instead of the system version */
#include "sb2_mac_glob.h"
#else
#include <glob.h>
#endif
#include <sys/stat.h>

#define dirent dirent64
#define __readdir(dirp) __readdir64 (dirp)

#define glob_t glob64_t
// SB2 - defined in glob.c
// #define __glob __glob64
#define globfree(pglob) globfree64 (pglob)

#undef stat
#define stat stat64
#undef __stat
#define __stat(file, buf) __xstat64 (_STAT_VER, file, buf)

#define NO_GLOB_PATTERN_P 1

#define COMPILE_GLOB64  1

#ifdef __APPLE__
/* macOS has no globfree64() at all. Free the array the same way the
 * vendored glob code expects (gl_offs slots are skipped). */
#include <stdlib.h>
void globfree64(glob64_t *pglob)
{
	if (pglob->gl_pathv != NULL) {
		size_t i;
		for (i = 0; i < pglob->gl_pathc; i++)
			free (pglob->gl_pathv[pglob->gl_offs + i]);
		free (pglob->gl_pathv);
		pglob->gl_pathv = NULL;
	}
	pglob->gl_pathc = 0;
}
#endif

#include "glob.c"

/* SB2
 * libc_hidden_def (glob64)
 */
