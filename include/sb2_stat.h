/*
 * SPDX-FileCopyrightText: Copyright (C) 2011 Nokia Corporation.
 * Author: Lauri T. Aarnio
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#ifndef SB2_STAT_H
#define SB2_STAT_H

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#ifdef __APPLE__
/*
 * Darwin does not declare "struct stat64" in its headers, but
 * libsystem_kernel still exports stat64(), fstat64(), lstat64() and
 * fstatat64(), which use the same layout as struct stat (all fields
 * are already 64-bit on 64-bit Darwin). Define a compatible type so
 * that the glibc-style wrappers compile and work on macOS.
 */
struct stat64 {
	dev_t		st_dev;
	mode_t		st_mode;
	nlink_t		st_nlink;
	ino_t		st_ino;
	uid_t		st_uid;
	gid_t		st_gid;
	dev_t		st_rdev;
	struct timespec	st_atimespec;
	struct timespec	st_mtimespec;
	struct timespec	st_ctimespec;
	struct timespec	st_birthtimespec;
	off_t		st_size;
	blkcnt_t	st_blocks;
	blksize_t	st_blksize;
	__uint32_t	st_flags;
	__uint32_t	st_gen;
	__int32_t	st_lspare;
	__int64_t	st_qspare[2];
};
#endif

extern int real_lstat(const char *path, struct stat *statbuf);
extern int real_lstat64(const char *path, struct stat64 *statbuf);
extern int real_stat(const char *path, struct stat *statbuf);
extern int real_stat64(const char *path, struct stat64 *statbuf);
extern int real_fstat(int fd, struct stat *statbuf);
extern int real_fstat64(int fd, struct stat64 *statbuf);
extern int real_fstatat(int dirfd, const char *path, struct stat *statbuf, int flags);
extern int real_fstatat64(int dirfd, const char *path, struct stat64 *statbuf, int flags);

extern int i_virtualize_struct_stat(const char *realfnname,
	struct stat *buf, struct stat64 *buf64);

#ifdef HAVE_STATX
extern int i_virtualize_struct_statx(const char *realfnname, struct statx *bufx);
#endif

extern int sb2_stat_file(const char *path, struct stat *buf, int *result_errno_ptr,
	int (*statfn_with_ver_ptr)(int ver, const char *filename, struct stat *buf),
	int ver,
	int (*statfn_ptr)(const char *filename, struct stat *buf));

extern int sb2_stat64_file(const char *path, struct stat64 *buf, int *result_errno_ptr,
	int (*stat64fn_with_ver_ptr)(int ver, const char *filename, struct stat64 *buf),
	int ver,
	int (*stat64fn_ptr)(const char *filename, struct stat64 *buf));

extern int sb2_fstat64(int fd, struct stat64 *statbuf);

#endif
