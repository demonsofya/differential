#ifndef DIFF_STRUCT_H_INCLUDED
#define DIFF_STRUCT_H_INCLUDED

struct DiffVariable_t {
    const char *variable_name;
    unsigned int variable_num;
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

 const DiffType_t DIFFTYPES_ARRAY[] = { // Знаю что хуйня, исправлю когда-нибудь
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
    SinHyperbolicOperation,
    CosHyperbolicOperation,
    TanOperation,
    TanHyperbolicOperation,
    ArcSinOperation,
    ArcCosOperation,
    ArcTanOperation,
    NaturalLogarithmOperation, 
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
    const char* latex_operation_name;
};

union value_t {
    Operation_t op_type_value;
    double num_type_value;
    DiffVariable_t *variable_type_value;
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
double RunSinHyperbolicOperation(double first_num, double second_num);
double RunCosHyperbolicOperation(double first_num, double second_num);
double RunTanOperation(double first_num, double second_num);
double RunTanHyperbolicOperation(double first_num, double second_num);
double RunArcSinOperation(double first_num, double second_num);
double RunArcCosOperation(double first_num, double second_num);
double RunArcTanOperation(double first_num, double second_num);
double RunNaturalLogarithmOperation(double first_num, double second_num);

int CountStringHashDJB2(const char *curr_string);

bool CheckIfOperationsArrayCorrect();

Operation_t const OPERATIONS_ARRAY[] = {
{ AddictionOperation,       "+",      CountStringHashDJB2("+"),   RunAddictionOperation       , Binary , "+"       },
{ SubstractionOperation,    "-",      CountStringHashDJB2("-"),   RunSubstractionOperation    , Binary , "-"       },
{ MultiplicationOperation,  "*",      CountStringHashDJB2("*"),   RunMultiplicationOperation  , Binary , "\\cdot"  },
{ DivisionOperation,        "/",      CountStringHashDJB2("/"),   RunDIvisionOperation        , Binary , "\\frac"  }, 
{ SinOperation,             "sin",    CountStringHashDJB2("sin"), RunSinOperation             , Unary  , "\\sin"   },
{ CosOperation,             "cos",    CountStringHashDJB2("cos"), RunCosOperation             , Unary  , "\\cos"   },
{ PowOperation,             "pow",    CountStringHashDJB2("pow"), RunPowOperation             , Binary , "^"       },
{ SinHyperbolicOperation,   "sh",     CountStringHashDJB2("sh"),  RunSinHyperbolicOperation   , Unary  , "\\sinh"  },
{ CosHyperbolicOperation,   "ch",     CountStringHashDJB2("ch"),  RunCosHyperbolicOperation   , Unary  , "\\cosh"  }, 
{ TanOperation,             "tg",     CountStringHashDJB2("tg"),  RunTanOperation             , Unary  , "\\tan"   },
{ TanHyperbolicOperation,   "th",     CountStringHashDJB2("th"),  RunTanHyperbolicOperation   , Unary  , "\\tanh"  },
{ ArcSinOperation,          "asin",   CountStringHashDJB2("asin"),RunArcSinOperation          , Unary  , "\\arcsin"},
{ ArcCosOperation,          "acos",   CountStringHashDJB2("acos"),RunArcCosOperation          , Unary  , "\\arccos"}, 
{ ArcTanOperation,          "atg",    CountStringHashDJB2("atg"), RunArcTanOperation          , Unary  , "\\arctg" },
{ NaturalLogarithmOperation,"ln",     CountStringHashDJB2("ln"),  RunNaturalLogarithmOperation, Unary  , "\\ln"    } };

const int OPERATIONS_COUNT = sizeof(OPERATIONS_ARRAY) / sizeof(Operation_t);

const bool OperationsArrayCheckingResult = CheckIfOperationsArrayCorrect();

extern DiffVariable_t *variables_array;
extern unsigned int variables_count;

DiffNode_t *GetDiffBaseFromFile();
void SkipSpaces(char **curr_pos);
DiffNode_t *ReadCurrNode(char **curr_symbol, DiffNode_t *parent_node);

bool FillTypeAndValue(char **curr_symbol, DiffNode_t *curr_node);
const Operation_t *CheckIfDataIsOperationAndReturnIt(char *data_string, int data_hash);
DiffVariable_t *GetVariable(char *data_string, int data_hash);

bool GetAndFillNumber(char **curr_symbol, DiffNode_t *curr_node, size_t data_len);
bool FillOperation(const Operation_t *curr_operation, char **curr_symbol, DiffNode_t *curr_node, size_t data_len);
char *GetNextWord(char **curr_symbol, size_t data_len);

bool FillVariable(char **curr_symbol, DiffNode_t *curr_node, DiffVariable_t *curr_variable, int data_len);

#endif // DIFF_STRUCT_H_INCLUDED
