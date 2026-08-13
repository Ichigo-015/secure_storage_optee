#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include <storage.h>
#include <object_delete.h>

TEE_Result TA_CreateEntryPoint(void) {
    return TEE_SUCCESS;
}

TEE_Result TA_DestroyEntryPoint(void) {

}

TEE_Result TA_OpenSessionEntryPoint(uint32_t paramTypes, TEE_Param params[4], void **sess_stx) {
    uint32_t exp_paramTypes = TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE,TEE_PARAM_TYPE_NONE,TEE_PARAM_TYPE_NONE);

    if (paramTypes != exp_paramTypes)
        return TEE_ERROR_BAD_PARAMETERS;

}

TEE_Result TA_CloseSessionEntryPoint(uint32_t *sess_ctx) {

}

TEE_Result TA_InvokeCommandEntryPoint(void *sess_ctx, uint32_t cmd_id, uint32_t paramTypes, TEE_Param params[]) {
    switch (cmd_id) {
        case TA_DELETE:
            object_delete(paramTypes, params);
            break;
        default:
            return TEE_ERROR_BAD_PARAMETERS;
    }
}