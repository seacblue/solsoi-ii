#include "./context.h"

#include <stdlib.h>

void context_manager_init(ContextManager *ctx) {
    ctx->em = malloc(sizeof(ErrorManager));

    error_manager_init(ctx->em);
}

void context_manager_free(ContextManager *ctx) {
    error_manager_free(ctx->em);
    free(ctx);
}