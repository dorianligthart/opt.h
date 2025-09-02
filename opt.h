#ifndef OPT_H
#define OPT_H
#include <stdint.h> //uint32_t

//iter is argv to option arg.
//offset in case of '='.
//argc is the amount of command line argument's arguments. in case of '=' its 0.
typedef struct t_vec3_ui32
{
	uint32_t	iter;
	uint32_t	offset;
	uint32_t	argc;
} t_vec3_ui32;

#ifdef OPT_IMPLEMENTATION
//FOR_EACH macro declarations:
#define OPT_EXPAND(...) OPT_EXPAND4(OPT_EXPAND4(OPT_EXPAND4(OPT_EXPAND4(__VA_ARGS__))))
//#define OPT_EXPAND4(...) OPT_EXPAND1(OPT_EXPAND1(OPT_EXPAND1(OPT_EXPAND1(__VA_ARGS__))))
#define OPT_EXPAND4(...) OPT_EXPAND3(OPT_EXPAND3(OPT_EXPAND3(OPT_EXPAND3(__VA_ARGS__))))
#define OPT_EXPAND3(...) OPT_EXPAND2(OPT_EXPAND2(OPT_EXPAND2(OPT_EXPAND2(__VA_ARGS__))))
#define OPT_EXPAND2(...) OPT_EXPAND1(OPT_EXPAND1(OPT_EXPAND1(OPT_EXPAND1(__VA_ARGS__))))
#define OPT_EXPAND1(...) __VA_ARGS__
#define OPT_PARENTHESES ()
#define OPT_FOR_EACH(macro, ...) \
			__VA_OPT__(OPT_EXPAND(OPT_FOR_EACH_HELPER(macro, __VA_ARGS__)))
#define OPT_FOR_EACH_HELPER(macro, a1, ...) \
			macro(a1) \
			__VA_OPT__(OPT_FOR_EACH_AGAIN OPT_PARENTHESES (macro, __VA_ARGS__))
#define OPT_FOR_EACH_AGAIN() OPT_FOR_EACH_HELPER

//OPT_ macro declarations:
#define OPT_ADDQUOTES(x) #x,
#define OPT_ENUM_PREFIX(arg) OPT_##arg,
//arg -> --arg    (optionally)
#define OPT_STR_PREFIX(arg) arg,

#ifndef OPT_DISABLE_GLOBALS //
#define OPT_INSERT_ENUM_AND_VARS(...)                               \
    enum opt_e {OPT_FOR_EACH(OPT_ENUM_PREFIX, __VA_ARGS__)};        \
	const char	*opt_names[OPT_COUNT + 1] =						    \
	            	{OPT_FOR_EACH(OPT_ADDQUOTES,					\
	    	     	OPT_FOR_EACH(OPT_STR_PREFIX, __VA_ARGS__))};	\
    t_vec3_ui32	opt_given[OPT_COUNT] = {0};
#else //#ifdef OPT_DISABLE_GLOBALS
#define OPT_INSERT_ENUM_AND_VARS(...)                           \
	enum opt_e {OPT_FOR_EACH(OPT_ENUM_PREFIX, __VA_ARGS__)};    \
    typedef struct t_opt_noglobal                               \
    {                                                           \
        const char  **names;                                    \
        t_vec3_ui32 *given;                                     \
    }                                                           \
                                                                \
	t_opt_noglobal	opt_get_vars(void)                          \
	{                                                           \
		t_opt_noglobal opt = {                                  \
			.names[OPT_COUNT] = {OPT_FOR_EACH(OPT_ADDQUOTES,    \
			       OPT_FOR_EACH(OPT_STR_PREFIX, __VA_ARGS__))}, \
			.given[OPT_COUNT] = {0},                            \
		};                                                      \
		return (opt);                                           \
	}

#endif //#ifdef OPT_DISABLE_GLOBALS
#endif //#ifdef OPT_IMPLEMENTATION
#endif //#ifndef OPT_H
