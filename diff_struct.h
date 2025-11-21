#ifndef DIFF_STRUCT_H_INCLUDED
#define DIFF_STRUCT_H_INCLUDED

struct DiffVariable_t {
    char *variable_name;
    int variable_num;
    int variable_hash;
    double variable_value;
};

enum DiffTypes {
    OperationType,
    VariableType,
    NumberType
};

struct DiffType_t {
    DiffTypes type_num;
    char *type_name;
};

 const DiffType_t DIFFTAYPES_ARRAY[] = { // Знаю что хуйня, исправлюю когда-нибудь
    {OperationType, "OP"},
    {VariableType,  "VAR"},
    {NumberType,    "NUM"}
};

enum Commands {
    AddictionOperation,
    SubstractionOperation,
    MultiplicationOperation,
    DivisionOperation
};

struct Operation_t {
    Commands operation_type;
    char *operation_name;
    int operation_hash;
};

union value_t {
    Operation_t op_type_value;
    double num_type_value;
    DiffVariable_t variable_type_value;
};

struct DiffNode_t {
    DiffTypes   type;
    DiffNode_t *left;
    DiffNode_t *right;
    value_t value;
};

struct DiffTree_t {
    DiffNode_t *root;
    int nodes_count;
};

int CountStringHashDJB2(const char *curr_string);

extern Operation_t OPERATIONS_ARRAY[] = {
{   AddictionOperation,     "+",    CountStringHashDJB2("+") }, // написать проверку, что все операции стоят на местах равных енамовскому значению
{   SubstractionOperation,  "-",    CountStringHashDJB2("-") },
{   MultiplicationOperation,"*",    CountStringHashDJB2("*") },
{   DivisionOperation,      "/",    CountStringHashDJB2("/") } };

const int OPERATIONS_COUNT = sizeof(OPERATIONS_ARRAY) / sizeof(Operation_t);

extern DiffVariable_t *variables_array;
extern unsigned int variables_count;

DiffNode_t *GetDiffBaseFromFile();
void SkipSpaces(char **curr_pos);
DiffNode_t *ReadCurrNode(char **curr_symbol);

bool FillTypeAndValue(char **curr_symbol, DiffNode_t *curr_node);
const Operation_t *CheckIfDataIsOperationAndReturnIt(char *data_string, int data_hash);
DiffVariable_t *GetVariable(char *data_string, int data_hash);

#endif // DIFF_STRUCT_H_INCLUDED
