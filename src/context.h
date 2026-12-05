#ifndef CONTEXT_H_
#define CONTEXT_H_

#include "./error.h"

typedef struct {
    ErrorManager *em;
} ContextManager;

void context_manager_init(ContextManager *ctx);
void context_manager_free(ContextManager *ctx);

#endif // CONTEXT_H_