// compat.h
#pragma once

// Removed obsolete BOOST_TIMER_ENABLE_DEPRECATED macros completely 
// as modern Boost libraries enforce namespace segregation natively.

#ifdef _WIN32
  // Windows equivalents for POSIX headers
  #include <io.h>        // _read, _write, _close
  #include <process.h>   // _getpid, etc.
  #include <windows.h>   // Sleep()

  // Numeric limits (instead of values.h)
  #include <limits.h>    // INT_MAX, INT_MIN
  #include <float.h>     // DBL_MAX, DBL_MIN

  // Provide simple wrappers for POSIX-like functions
  inline void sleep_seconds(unsigned int sec) {
      Sleep(sec * 1000);
  }

  inline int close_fd(int fd) {
      return _close(fd);
  }

  inline int read_fd(int fd, void* buf, unsigned int count) {
      return _read(fd, buf, count);
  }

  inline int write_fd(int fd, const void* buf, unsigned int count) {
      return _write(fd, buf, count);
  }

#else
  // Linux/Unix headers
  #include <unistd.h>
  // Replaced obsolete <values.h> with modern cross-platform standard limit headers
  #include <climits>
  #include <cfloat>
#endif