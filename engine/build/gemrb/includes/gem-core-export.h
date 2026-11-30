
#ifndef GEM_EXPORT_H
#define GEM_EXPORT_H

#ifdef GEM_STATIC_DEFINE
#  define GEM_EXPORT
#  define GEM_NO_EXPORT
#else
#  ifndef GEM_EXPORT
#    ifdef gemrb_core_EXPORTS
        /* We are building this library */
#      define GEM_EXPORT __attribute__((visibility("default")))
#    else
        /* We are using this library */
#      define GEM_EXPORT __attribute__((visibility("default")))
#    endif
#  endif

#  ifndef GEM_NO_EXPORT
#    define GEM_NO_EXPORT __attribute__((visibility("hidden")))
#  endif
#endif

#ifndef GEM_DEPRECATED
#  define GEM_DEPRECATED 
#endif

#ifndef GEM_DEPRECATED_EXPORT
#  define GEM_DEPRECATED_EXPORT GEM_EXPORT GEM_DEPRECATED
#endif

#ifndef GEM_DEPRECATED_NO_EXPORT
#  define GEM_DEPRECATED_NO_EXPORT GEM_NO_EXPORT GEM_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef GEM_NO_DEPRECATED
#    define GEM_NO_DEPRECATED
#  endif
#endif

// msvc requires dllexport for templated functions
// GEM_EXPORT_T is also useful anywhere else we want to force default visibility
#ifdef WIN32
	#define GEM_EXPORT_T __declspec(dllexport)
#else
	#define GEM_EXPORT_T GEM_EXPORT
#endif
// Make sure we don't link to static libraries
// This causes hard to debug errors due to multiple heaps.
#if defined(_MSC_VER) && !defined(_DLL)
  #error GemRB must be dynamically linked with runtime libraries on win32.
#endif
#endif /* GEM_EXPORT_H */
