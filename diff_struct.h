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

 const DiffType_t DIFFTYPES_ARRAY[] = { // Знаю что хуйня, исправлюю когда-нибудь
    {OperationType, "OP"},
    {VariableType,  "VAR"},
    {NumberType,    "NUM"}
};

enum Operations {
    AddictionOperation,
    SubstractionOperation,
    MultiplicationOperation,
    DivisionOperation,
    SinOperation,
    CosOperation,
    PowOperation,
    ShOperation,
    ChOperation
};

enum OperationArgumentsCount {
    Binary,
    Unary
};

struct Operation_t {
    Operations operation_type;
    const char *operation_name;
    int operation_hash;
    double (*operation_func_ptr) (double first_num, double second_num);
    OperationArgumentsCount arguments_count;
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
    DiffNode_t *parent;
};

struct DiffTree_t {
    DiffNode_t *root;
    int nodes_count;
};

double RunAddictionOperation(double first_num, double second_num);
double RunMultiplicationOperation(double first_num, double second_num);
double RunDIvisionOperation(double first_num, double second_num);
double RunSubstractionOperation(double first_num, double second_num);
double RunSinOperation(double first_num, double second_num);
double RunCosOperation(double first_num, double second_num);
double RunPowOperation(double first_num, double second_num);

int CountStringHashDJB2(const char *curr_string);

bool CheckIfOperationsArrayCorrect();

Operation_t const OPERATIONS_ARRAY[] = {
{ AddictionOperation,     "+",  CountStringHashDJB2("+"),   RunAddictionOperation      , Binary },
{ SubstractionOperation,  "-",  CountStringHashDJB2("-"),   RunSubstractionOperation   , Binary },
{ MultiplicationOperation,"*",  CountStringHashDJB2("*"),   RunMultiplicationOperation , Binary },
{ DivisionOperation,      "/",  CountStringHashDJB2("/"),   RunDIvisionOperation       , Binary }, 
{ SinOperation,           "sin",CountStringHashDJB2("sin"), RunSinOperation            , Unary  },
{ CosOperation,           "cos",CountStringHashDJB2("cos"), RunCosOperation            , Unary  },
{ PowOperation,           "pow",CountStringHashDJB2("pow"), RunPowOperation            , Binary } };

const int OPERATIONS_COUNT = sizeof(OPERATIONS_ARRAY) / sizeof(Operation_t);

const bool OperationsArrayCheckingResult = CheckIfOperationsArrayCorrect();

DiffNode_t *GetDiffBaseFromFile();
void SkipSpaces(char **curr_pos);
DiffNode_t *ReadCurrNode(char **curr_symbol, DiffVariable_t *variables_array, unsigned int variables_count, DiffNode_t *parent_node);

bool FillTypeAndValue(char **curr_symbol, DiffNode_t *curr_node, DiffVariable_t *variables_array, unsigned int variables_count);
const Operation_t *CheckIfDataIsOperationAndReturnIt(char *data_string, int data_hash);
DiffVariable_t *GetVariable(char *data_string, int data_hash, DiffVariable_t *variables_array, unsigned int variables_count);

bool GetEndFillNumber(char **curr_symbol, DiffNode_t *curr_node, size_t data_len);
bool FillOperation(const Operation_t *curr_operation, char **curr_symbol, DiffNode_t *curr_node, size_t data_len);
char *GetNextWord(char **curr_symbol, size_t data_len);

bool FillVariable(char **curr_symbol, DiffNode_t *curr_node, DiffVariable_t *curr_variable, int data_len);

#endif // DIFF_STRUCT_H_INCLUDED
