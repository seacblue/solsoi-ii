#ifndef PARSER_H_
#define PARSER_H_

#include "./context.h"
#include "./lexer.h"

/** 
 * REMEMBER TO UPDATE THIS AND IMPLEMENTATION COMMENT SIMULTANEOUSLY!
 * 
 * Start symbol: Program
 * 
 * Program              := ε | FunctionList
 * FunctionList         := Function | Function FunctionList
 * Function             := Type Ident '(' ParamsDefList ')' Block
 * Block                := '{' StatementList '}'
 * StatementList        := ε | StatementList_
 * StatementList_       := Statement | StatementList_ Statement
 * Statement            :=
 *      | SimpleStatement ';'
 *      | CompoundStatement
 *      | Block
 * 
 * SimpleStatement      := 
 *      | ε
 *      | DefStatement
 *      | AssignStatement
 *      | BreakStatement
 *      | ContinueStatement
 *      | ReturnStatement
 * 
 * CompoundStatement    :=
 *      | IfStatement
 *      | ForStatement
 *      | WhileStatement
 * 
 * DefStatement         := Type VarDefList_
 * AssignStatement      := LeftVal '=' RightVal | RightVal
 * BreakStatement       := 'break'
 * ContinueStatement    := 'continue'
 * ReturnStatement      := 'return' [ RightVal ]
 * 
 * IfStatement          := 'if' '(' Condition ')' Block [ 'else' Block ] 
 * ForStatement         := 'for' '(' ForInitial ';' ForCondition ';' ForAssign ')' Block
 * WhileStatement       := 'while' '(' Condition ')' Block
 * 
 * ForInitial           := ε | DefStatement | AssignStatement
 * ForCondition         := ε | Condition
 * ForAssign            := ε | AssignStatement
 * Condition            := RightVal
 * 
 * Type                 := TypeInt | TypeString | TypeFloat | TypeVoid
 * TypeInt              := 'int'
 * TypeString           := 'string'
 * TypeFloat            := 'float'
 * TypeVoid             := 'void'
 * 
 * Var                  := Ident
 * Value                := Integer | Decimal | String
 * Integer              := NUMBER
 * String               := STRING
 * Decimal              := 
 *      | Integer '.' [ Integer ]
 *      | '.' Integer
 * 
 * LeftVal              := Var
 * RightVal             := Equality
 * Equality             := Relation | Equality EqualityOp Relation
 * Relation             := Additive | Relation RelationOp Additive
 * Additive             := Multiplicative | Additive AdditiveOp Multiplicative
 * Multiplicative       := Unary | Multiplicative MultiplicativeOp Unary
 * Unary                := Primary | UnaryOp Unary
 * Primary              := Val | '(' RightVal ')'
 * 
 * EqualityOp           := BinaryEqOp  | BinaryNeqOp
 * RelationOp           := BinaryGtOp  | BinaryLtOp  | BinaryGteOp | BinaryLteOp
 * AdditiveOp           := BinaryAddOp | BinarySubOp
 * MultiplicativeOp     := BinaryMulOp | BinaryDivOp | BinaryModOp
 * UnaryOp              := UnaryPlusOp | UnaryMinusOp
 * 
 * BinaryAddOp          := '+'
 * BinarySubOp          := '-'
 * BinaryMulOp          := '*'
 * BinaryDivOp          := '/'
 * BinaryModOp          := '%'
 * BinaryGtOp           := '>'
 * BinaryLtOp           := '<'
 * BinaryGteOp          := '>='
 * BinaryLteOp          := '<='
 * BinaryEqOp           := '=='
 * BinaryNeqOp          := '!='
 * 
 * UnaryPlusOp          := '+'
 * UnaryMinusOp         := '-'
 * 
 * Val                  := Var | Value | FunctionCall
 * FunctionCall         := Ident '(' ParamsImpList ')'
 * 
 * ParamsDefList        := ε | ParamsDefList_
 * ParamsDefList_       := ParamsDef | ParamsDefList_ ',' ParamsDef
 * ParamsDef            := Type Var
 * ParamsImpList        := ε | ParamsImpList_
 * ParamsImpList_       := ParamsImp | ParamsImpList_ ',' ParamsImp
 * ParamsImp            := RightVal
 * VarDefList           := ε | VarDefList_
 * VarDefList_          := VarDef | VarDefList_ ',' VarDef
 * VarDef               := Var [ '=' RightVal ]
 */

typedef enum {
    AST_PROGRAM,
    AST_FUNCTION_LIST,
    AST_FUNCTION,
    AST_BLOCK,
    AST_STATEMENT_LIST,
    AST_STATEMENT,
    AST_SIMPLE_STATEMENT,
    AST_COMPOUND_STATEMENT,
    AST_DEF_STATEMENT,
    AST_ASSIGN_STATEMENT,
    AST_BREAK_STATEMENT,
    AST_CONTINUE_STATEMENT,
    AST_RETURN_STATEMENT,
    AST_IF_STATEMENT,
    AST_FOR_STATEMENT,
    AST_WHILE_STATEMENT,
    AST_FOR_INITIAL,
    AST_FOR_CONDITION,
    AST_FOR_ASSIGN,
    AST_CONDITION,
    AST_TYPE,
    AST_TYPE_INT,
    AST_TYPE_STRING,
    AST_TYPE_FLOAT,
    AST_TYPE_VOID,
    AST_VAR,
    AST_VALUE,
    AST_INTEGER,
    AST_STRING,
    AST_DECIMAL,
    AST_LEFT_VAL,
    AST_RIGHT_VAL,
    AST_EQUALITY,
    AST_RELATION,
    AST_ADDITIVE,
    AST_MULTIPLICATIVE,
    AST_UNARY,
    AST_PRIMARY,
    AST_EQUALITY_OP,
    AST_RELATION_OP,
    AST_ADDITIVE_OP,
    AST_MULTIPLICATIVE_OP,
    AST_UNARY_OP,
    AST_BINARY_ADD_OP,
    AST_BINARY_SUB_OP,
    AST_BINARY_MUL_OP,
    AST_BINARY_DIV_OP,
    AST_BINARY_MOD_OP,
    AST_BINARY_GT_OP,
    AST_BINARY_LT_OP,
    AST_BINARY_GTE_OP,
    AST_BINARY_LTE_OP,
    AST_BINARY_EQ_OP,
    AST_BINARY_NEQ_OP,
    AST_UNARY_PLUS_OP,
    AST_UNARY_MINUS_OP,
    AST_VAL,
    AST_FUNCTION_CALL,
    AST_PARAMS_DEF_LIST,
    AST_PARAMS_DEF,
    AST_PARAMS_IMP_LIST,
    AST_PARAMS_IMP,
    AST_VAR_DEF_LIST,
    AST_VAR_DEF,
} EnumAST;

typedef struct {
    EnumAST type;
    const char *msg;
} ASTPair;

typedef union {
    int int_value;              // 4 bytes
    const char* string_value;   // 8 bytes
    float float_value;          // 4 bytes
} ASTValue;

typedef struct AST AST;

struct AST {
    ASTValue value;
    EnumAST type;
    size_t line, col;

    AST **child_list;
    size_t child_list_size, child_list_max_size;
};

typedef struct {
    const ContextManager *ctx;

    const char *file_name;
    Token **tok_list;
    Token **scan;

    AST *ast;

    size_t tok_list_size, tok_list_ptr;
} Parser;

void ast_append_child(AST *ast, AST* child);

void ast_print_tree(AST *ast);
void ast_print(AST *ast);

void parser_run(ContextManager *ctx, Parser *ps, const char *file_name, Token **tok_list, size_t tok_list_size);

void parser_free(Parser *ps);

#endif // PARSER_H_