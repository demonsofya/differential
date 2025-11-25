#ifndef DIFF_STRUCT_H_INCLUDED
#define DIFF_STRUCT_H_INCLUDED

struct DiffVariable_t {
    const char *variable_name;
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
    const char *type_name;
};

 const DiffType_t DIFFTAYPES_ARRAY[] = { // Знаю что хуйня, исправлюю когда-нибудь
    {OperationType, "OP"},
    {VariableType,  "VAR"},
    {NumberType,    "NUM"}
};

enum Operations {
    AddictionOperation,
    SubstractionOperation,
    MultiplicationOperation,
    DivisionOperation,
    OperationsCount
};

enum OperationArgumetsCount {
    Binary,
    Unary
};

struct Operation_t {
    Operations operation_type;
    const char *operation_name;
    int operation_hash;
    double (*operation_func_ptr) (double first_num, double second_num);
    OperationArgumetsCount arguments_count;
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

extern const Operation_t* const OPERATIONS_ARRAY;

Operation_t *FillOperationsArray() ;
/*
Operation_t const OPERATIONS_ARRAY[] = {
{   AddictionOperation,     "+",    CountStringHashDJB2("+") }, // написать проверку, что все операции стоят на местах равных е
{   SubstractionOperation,  "-",    CountStringHashDJB2("-") },
{   MultiplicationOperation,"*",    CountStringHashDJB2("*") },
{   DivisionOperation,      "/",    CountStringHashDJB2("/") } };
*/

//const int OPERATIONS_COUNT = sizeof(OPERATIONS_ARRAY) / sizeof(Operation_t);

extern DiffVariable_t *variables_array;
extern unsigned int variables_count;

DiffNode_t *GetDiffBaseFromFile();
void SkipSpaces(char **curr_pos);
DiffNode_t *ReadCurrNode(char **curr_symbol);

bool FillTypeAndValue(char **curr_symbol, DiffNode_t *curr_node);
const Operation_t *CheckIfDataIsOperationAndReturnIt(char *data_string, int data_hash);
DiffVariable_t *GetVariable(char *data_string, int data_hash);

#endif // DIFF_STRUCT_H_INCLUDED
