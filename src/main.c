#define _GNU_SOURCE

#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>


void put_bytes(long int);


int main(int argc, char *argv[]) {
	if (argc < 2) {
		fprintf(stderr,
			"Usage: %s \"/path/to/file\"\n",
			argv[0]);
		return 1;
	}

	int status_code;
	int exists_status;
	struct stat stat;

	for (int i = 1; i < argc; i++) {
		exists_status = access(argv[i], F_OK);
		if (exists_status != 0) {
			printf("File \"%s\" not found!\n",
				argv[i]);
			continue;
		}

		status_code = lstat(argv[i], &stat);
		if (status_code != 0) {
			perror(argv[i]);
			continue;
		}

		/* output stuff */
		switch (stat.st_mode & S_IFMT) {
			case S_IFSOCK:
				fputs("Socket: ", stdout);
				break;
			case S_IFLNK:
				fputs("Symbolic Link: ", stdout);
				break;
			case S_IFREG:
				fputs("Regular File: ", stdout);
				break;
			case S_IFBLK:
				fputs("Block Device: ", stdout);
				break;
			case S_IFDIR:
				fputs("Directory: ", stdout);
				break;
			case S_IFCHR:
				fputs("Character Device: ", stdout);
				break;
			case S_IFIFO:
				fputs("FIFO: ", stdout);
				break;
			default:
				fputs("? File: ", stdout);
				break;
		}
		puts(argv[i]);
		printf("| Inode:           %lu\n", stat.st_ino);
		printf("| Number of links: %lu\n", stat.st_nlink);
		printf("| Owner ID:        %u\n", stat.st_uid);
		printf("| Group ID:        %u\n", stat.st_gid);
		printf("| Permissions:     %o\n", stat.st_mode & 0777);
		put_bytes(stat.st_size);

		if (i != argc - 1) putchar('\n');
	}

	return 0;
}


void put_bytes(long int bytes) {
	static const char division[4][3] = {
		"B",
		"KB",
		"MB",
		"GB"
	};

	int kind = 0;
	double dbytes = (double)bytes;
	while (bytes > 4096 && kind < 4) {
		bytes /= 1024;
		dbytes /= 1024.;
		kind++;
	}

	if (kind > 0)
		printf("+ File size: %.3lf %s\n", dbytes, division[kind]);
	else
		printf("+ File size: %ld %s\n", bytes, division[kind]);
}
