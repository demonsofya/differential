#include "diff_struct.h"

DiffTree_t *GetGraph(int *x_size, int *y_size);

DiffNode_t *GetNumber(char **curr_symbol);
DiffNode_t *GetSubstractionOrAddiction(char **curr_symbol);
DiffNode_t *GetMultiplicationOrDivision(char **curr_symbol);
DiffNode_t *GetBracket(char **curr_symbol);
DiffNode_t *GetFunction(char **curr_symbol);
DiffNode_t *GetPow(char **curr_symbol);
DiffNode_t *GetVariable(char **curr_symbol);

char *GetWord(char **curr_symbol, size_t data_len);
void SyntaxError(const char *file_name, const char *function_name, int line_number);