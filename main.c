#define OPT_IMPLEMENTATION
//#define OPT_DISABLE_GLOBALS
#include "opt.h"

#include <stdbool.h> //bool, false, true 
#include <string.h> //strncmp()
#include <ctype.h> //isprint()
#include <stdio.h> //printf(), 
#include <stdlib.h>

void opt_short(char **argv, uint32_t *y, uint32_t *i)
{ 
	(void)argv;
	(void)i;
	(void)y;
}  
void opt_long(char **argv, uint32_t *y, uint32_t *i)
{ 
	(void)argv;
	(void)i;
	(void)y;
}  

//TODO: add double letter support.
bool opt_parse_argv_into_optdata(int argc, const char **argv,
         const char **names, t_vec3_ui32 *given)
{
	uint32_t	i;
	uint32_t	p;
	uint32_t	v;

	p = 0;
	while (p < argc)
	{
		i = 0;
		if (argv[p][i] == '-' && argv[p][++i] == '-' && ++i)
		{
			v = 0;
			while (strncmp(argv[p] + i, names[v], 0) != 0)
				v++;
			if (strncmp(argv[p] + i, names[v], 0) != 0)
				return (printf("Error: cant find option: %s\n", argv[p] + i), false);
			given[v].iter = p;
			given[v].offset = i;
			given[v].argc = 0;
			while (argv[p + given[v].argc][i] && argv[p + given[v].argc][i] != '-')
				(given[v].argc)++;
		}
		p++;
	}
	return (true);
}

//items are lowercase because macros can't decapitalise.
//make sure to provide COUNT as the last element.
OPT_INSERT_ENUM_AND_VARS(help, version, verbose, COUNT);

int main(int argc, const char **argv)
{
	printf("OPT_COUNT = %u\n", OPT_COUNT);
	//t_optdata_noglobal opt = opt_get_vars(); //uncomment if OPT_DISABLE_GLOBALS
	for (uint32_t i = 0; i < OPT_COUNT; ++i)
		printf("option[%u]:'%s'\n", i, opt_names[i]); //_ -> . if OPT_DISABLE_GLOBALS

	if (opt_parse_argv_into_optdata(argc, argv, opt_names, opt_given) == false) //_ -> . 
		return (1);

	for (size_t i = 0; i < OPT_COUNT; ++i)
		printf("option[%zu]:'%s'\n", i, argv[opt_given[i].iter]); //_ -> . if OPT_DISABLE_GLOBALS
	return (0);
}
