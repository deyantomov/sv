#pragma once

#ifdef SV_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
	size_t length;
	char *buffer;
} StringView;

StringView *sv_new(char *cstr)
{
	StringView *sv = malloc(sizeof(StringView));
	sv->length = strlen(cstr);
	sv->buffer = cstr;
	return sv;
}

void sv_slice_left(StringView *sv, size_t n)
{
	if (n > sv->length) {
		n = sv->length;
	}

	sv->length -= n;
	sv->buffer += n;
}

void sv_slice_right(StringView *sv, size_t n)
{
	if (n > sv->length) {
		n = sv->length;
	}

	sv->length -= n;
}

void sv_trim_left(StringView *sv)
{
	while(sv->buffer[0] == ' '  ||
		  sv->buffer[0] == '\t' ||
		  sv->buffer[0] == '\n') 
	{
		sv_slice_left(sv, 1);
	}
}

void sv_trim_right(StringView *sv)
{
	while(sv->buffer[sv->length - 1] == ' '  ||
		  sv->buffer[sv->length - 1] == '\t' ||
		  sv->buffer[sv->length - 1] == '\n') 
	{
		sv_slice_right(sv, 1);
	}
}

void sv_trim(StringView *sv) {
	sv_trim_left(sv);
	sv_trim_right(sv);
}

StringView *sv_split_by_delim(StringView *sv, char delim)
{
	size_t i = 0;
	bool is_found = false;
	while(i < sv->length) {
		if (sv->buffer[i] == delim) {
			is_found = true;
			break;	
		}

		i++;
	}

	if (!is_found) {
		return sv_new(sv->buffer);
	}

	StringView *new = sv_new(sv->buffer);
	
	sv_slice_left(sv, i + 1);
	sv_slice_right(new, new->length - (i + 1));

	return new;
}

void sv_print(StringView *sv)
{
	printf("%.*s\n", sv->length, sv->buffer);
}
#endif
