#include "./context.h"

#include <stdlib.h>

void context_manager_free(ContextManager *ctx) {
    error_manager_free(&ctx->em);
    free(ctx);
}