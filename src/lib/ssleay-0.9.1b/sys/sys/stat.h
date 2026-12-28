#ifndef _SYS_STAT_H
#define _SYS_STAT_H
/* newlib, as big as it is on the EE */
struct stat { short st_dev; unsigned short st_ino; unsigned int st_mode; unsigned short st_nlink,st_uid,st_gid; short st_rdev; long st_size; long st_atime,st_spare1,st_mtime,st_spare2,st_ctime,st_spare3,st_blksize,st_blocks,st_spare4[2]; };
int stat(const char *, struct stat *);
#endif
