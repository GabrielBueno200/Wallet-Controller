#ifndef PLATFORM_H
#define PLATFORM_H

#ifdef _WIN32
    #include <direct.h>
    #define OS_MKDIR(p)  _mkdir(p)
    #define OS_RMDIR(p)  _rmdir(p)
    #define PATH_SEP     "\\"
#else
    #include <sys/stat.h>
    #include <unistd.h>
    #define OS_MKDIR(p)  mkdir((p), 0755)
    #define OS_RMDIR(p)  rmdir(p)
    #define PATH_SEP     "/"
#endif

#endif /* PLATFORM_H */
