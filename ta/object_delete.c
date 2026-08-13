#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <storage.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

static TEE_Result object_delete(uint32_t paramTypes, TEE_Param params[4]) {
    uint32_t exp_paramTypes = TEE_PARAM_TYPES(TA_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

    if (paramTypes != exp_paramTypes)
        return TEE_ERROR_BAD_PARAMETERS;

    TEE_ObjectHandle object_handle = TEE_HANDLE_NULL;
    memset(&object_handle, 0, sizeof(TEE_ObjectHandle));
    TEE_Result res = TEE_ERROR_GENERIC;
    char *obj_id = NULL;
    size_t obj_id_sz = 0;

    obj_id_sz = params[0].memref.size;
    obj_id = TEE_Malloc(obj_id_sz);

    if (obj_id == NULL)
        return TEE_ERROR_OUT_OF_MEMORY;

    //共有メモリbuffer内のデータをTAに移す
    TEE_MemMove(obj_id, params[0].memref.buffer, obj_id_sz);

    //対応なファイルを探す
    res = TEE_OpenPersistentObject(TEE_STORAGE_PRIVATE, obj_id, obj_id_sz, TEE_DATA_FLAG_ACCESS_WRITE_READ | TEE_DATA_FLAG_ACCESS_WRITE_META, &object_handle);

    TEE_CloseAndDeletePersistentObject(&object_handle);
    TEE_Free(obj_id);
}