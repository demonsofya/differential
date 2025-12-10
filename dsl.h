#ifdef DEFINE_DSL

#ifndef DSL_H_INCLUDED
#define DSL_H_INCLUDED

#define dL GetNodeDifferential(node->left)
#define dR GetNodeDifferential(node->right)

#define cR CopyNode(node->right)
#define cL CopyNode(node->left)

#define ADD_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[AddictionOperation])

#define MUL_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[MultiplicationOperation])

#define SUB_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[SubstractionOperation]) 

#define DIV_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[DivisionOperation]) 

#define COS_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[CosOperation]) 

#define SIN_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[SinOperation]) 

#define POW_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[PowOperation]) 

#define SHIN_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[SinHyperbolicOperation])

#define CHOS_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[CosHyperbolicOperation])

#define LN_(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[NaturalLogarithmOperation])

#define CreateNumNode(value) \
    CreateNewNumNode(NumberType, NULL, NULL, value)


#define GET_NODE_NUM_VALUE(node) node->value.num_type_value

#define GET_OPERATION_FUNC_PTR(node) node->value.op_type_value.operation_func_ptr
#define GET_OPERATION_TYPE(node) node->value.op_type_value.operation_type
#define GET_OPERATION_ARGUMENTS_COUNT(node) node->value.op_type_value.arguments_count
#define GET_OPERATION_VALUE(node) node->value.op_type_value
#define GET_OPERATION_TEX_NAME(node) node->value.op_type_value.latex_operation_name
#define GET_OPERATION_NAME(node) node->value.op_type_value.operation_name

#define GET_VARIABLE_NAME(node) node->value.variable_type_value->variable_name
#define GET_VARIABLE_VALUE(node) node->value.variable_type_value->variable_value
#define GET_VARIABLE_HASH(node) node->value.variable_type_value->variable_hash

#endif // DSL_H_INCLDUED
#endif // DEFINE_DSL


#ifdef UNDEF_DSL

#ifndef UNDEF_DSL_H_INCLUDED
#define UNDEF_DSL_H_INCLUDED

#undef dL
#undef dR

#undef cR
#undef cL

#undef ADD_
#undef MUL_

#endif // UNDEF_DSL_H_INCLUDED
#endif // UNDEF_DSL