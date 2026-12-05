#include "./parser.h"

#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

/** 
 * 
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

const ASTPair ast_list[] = {
    { AST_PROGRAM,               "Program"                   },
    { AST_FUNCTION_LIST,         "FunctionList"              },
    { AST_FUNCTION,              "Function"                  },
    { AST_BLOCK,                 "Block"                     },
    { AST_STATEMENT_LIST,        "StatementList"             },
    { AST_STATEMENT,             "Statement"                 },
    { AST_SIMPLE_STATEMENT,      "SimpleStatement"           },
    { AST_COMPOUND_STATEMENT,    "CompoundStatement"         },
    { AST_DEF_STATEMENT,         "DefStatement"              },
    { AST_ASSIGN_STATEMENT,      "AssignStatement"           },
    { AST_BREAK_STATEMENT,       "BreakStatement"            },
    { AST_CONTINUE_STATEMENT,    "ContinueStatement"         },
    { AST_RETURN_STATEMENT,      "ReturnStatement"           },
    { AST_IF_STATEMENT,          "IfStatement"               },
    { AST_FOR_STATEMENT,         "ForStatement"              },
    { AST_WHILE_STATEMENT,       "WhileStatement"            },
    { AST_FOR_INITIAL,           "ForInitial"                },
    { AST_FOR_CONDITION,         "ForCondition"              },
    { AST_FOR_ASSIGN,            "ForAssign"                 },
    { AST_CONDITION,             "Condition"                 },
    { AST_TYPE,                  "Type"                      },
    { AST_TYPE_INT,              "TypeInt"                   },
    { AST_TYPE_STRING,           "TypeString"                },
    { AST_TYPE_FLOAT,            "TypeFloat"                 },
    { AST_TYPE_VOID,             "TypeVoid"                  },
    { AST_VAR,                   "Var"                       },
    { AST_VALUE,                 "Value"                     },
    { AST_INTEGER,               "Integer"                   },
    { AST_STRING,                "String"                    },
    { AST_DECIMAL,               "Decimal"                   },
    { AST_LEFT_VAL,              "LeftVal"                   },
    { AST_RIGHT_VAL,             "RightVal"                  },
    { AST_EQUALITY,              "Equality"                  },
    { AST_RELATION,              "Relation"                  },
    { AST_ADDITIVE,              "Additive"                  },
    { AST_MULTIPLICATIVE,        "Multiplicative"            },
    { AST_UNARY,                 "Unary"                     },
    { AST_PRIMARY,               "Primary"                   },
    { AST_EQUALITY_OP,           "EqualityOp"                },
    { AST_RELATION_OP,           "RelationOp"                },
    { AST_ADDITIVE_OP,           "AdditiveOp"                },
    { AST_MULTIPLICATIVE_OP,     "MultiplicativeOp"          },
    { AST_UNARY_OP,              "UnaryOp"                   },
    { AST_BINARY_ADD_OP,         "BinaryAddOp"               },
    { AST_BINARY_SUB_OP,         "BinarySubOp"               },
    { AST_BINARY_MUL_OP,         "BinaryMulOp"               },
    { AST_BINARY_DIV_OP,         "BinaryDivOp"               },
    { AST_BINARY_MOD_OP,         "BinaryModOp"               },
    { AST_BINARY_GT_OP,          "BinaryGtOp"                },
    { AST_BINARY_LT_OP,          "BinaryLtOp"                },
    { AST_BINARY_GTE_OP,         "BinaryGteOp"               },
    { AST_BINARY_LTE_OP,         "BinaryLteOp"               },
    { AST_BINARY_EQ_OP,          "BinaryEqOp"                },
    { AST_BINARY_NEQ_OP,         "BinaryNeqOp"               },
    { AST_UNARY_PLUS_OP,         "UnaryPlusOp"               },
    { AST_UNARY_MINUS_OP,        "UnaryMinusOp"              },
    { AST_VAL,                   "Val"                       },
    { AST_FUNCTION_CALL,         "FunctionCall"              },
    { AST_PARAMS_DEF_LIST,       "ParamsDefList"             },
    { AST_PARAMS_DEF,            "ParamsDef"                 },
    { AST_PARAMS_IMP_LIST,       "ParamsImpList"             },
    { AST_PARAMS_IMP,            "ParamsImp"                 },
    { AST_VAR_DEF_LIST,          "VarDefList"                },
    { AST_VAR_DEF,               "VarDef"                    },
};

static void parser_parse_program(Parser *ps);

#define ast_assign_value_int(ast, int_value) \
    ast->value.int_value = int_value
#define ast_assign_value_string(ast, string_value) \
    ast->value.string_value = int_value
#define ast_assign_value_float(ast, float_value) \
    ast->value.float_value = float_value

void ast_append_child(AST *ast, AST* child) {
    assert(false && "not implemented yet");
}

void ast_print_tree(AST *ast) {
    assert(false && "not implemented yet");
}

void ast_print(AST *ast) {
    assert(false && "not implemented yet");
}

void parser_run(ContextManager *ctx, Parser *ps, const char *file_name, Token **tok_list, size_t tok_list_size) {
    ps->ctx = ctx;

    ps->file_name = file_name;
    ps->tok_list = tok_list;
    ps->scan = (Token**) ps->tok_list;

    ps->tok_list_size = tok_list_size;
    ps->tok_list_ptr = 0;

    AST *new_ast = malloc(sizeof(AST));
    *new_ast = (AST) {
        // TODO: to be implemented
    };
    ps->ast = new_ast;

    // Start symbol: Program
    parser_parse_program(ps);
}

/** 
 * Program := ε | FunctionList
 */
void parser_parse_program(Parser *ps) {
    if (ps->tok_list_ptr == ps->tok_list_size) {
        return;
    }
    // TODO: to be implemented
}

void parser_free(Parser *ps) {
    // Do nothing because lexer owns the tok_list
    (void) ps;
}