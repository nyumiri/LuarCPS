#ifndef CPS_TYPES_H
#define CPS_TYPES_H

#if defined(__i386__) || defined(_M_IX86)
    typedef unsigned int    size_t;
    typedef int             ssize_t;
#elif defined(__x86_64__) || defined(_M_X64)
    typedef unsigned long    size_t;
    typedef long             ssize_t;
#else
    #error "[ERROR] CPS: UNKNOWN ARCHTECTURE"
#endif

#endif // CPS_TYPES_H