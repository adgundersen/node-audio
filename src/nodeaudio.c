#include <assert.h>
#include <node_api.h>
#include <stdio.h>

#include "audio_handler.h"


#define DECLARE_NAPI_METHOD(name, func) { name, 0, func, 0, 0, 0, napi_default, 0 }

napi_value Initialize(napi_env env, napi_callback_info info) 
{
  (void) info;
  AH_initialize();
  return NULL;
}

napi_value FillInputBuffer(napi_env env, napi_callback_info info) 
{
  (void) info;
  AH_fillInputBuffer();
  return NULL;
}


napi_value ReturnInputBuffer(napi_env env, napi_callback_info info) 
{
  (void) info;
  napi_status status;
  void* data;
  size_t byte_length;

  AH_resetInputBuffer(&data, &byte_length);

  napi_value buffer;
  status = napi_create_arraybuffer( env, 
                                    byte_length, 
                                    &data, 
                                    &buffer );
  assert(status == napi_ok);

  return buffer;
}


static napi_value FeedOutputBuffer(napi_env env, napi_callback_info info) 
{
  napi_status status;
  void* data;
  size_t byte_length;
  napi_value arraybuffer;

  size_t argc = 1; /* parse args */
  napi_value args[1];
  status = napi_get_cb_info(env, info, &argc, args, NULL, NULL);
  assert(status == napi_ok);

  arraybuffer = args[0];

  status = napi_get_arraybuffer_info( env,
                                      arraybuffer,
                                      &data,
                                      &byte_length );
  assert(status == napi_ok);

  AH_feedOutputBuffer(data, &byte_length);
  return NULL;
}


napi_value Init(napi_env env, napi_value exports) 
{
  napi_status status;

  napi_property_descriptor desc[] = {
    DECLARE_NAPI_METHOD("fill_input_buffer", FillInputBuffer),
    DECLARE_NAPI_METHOD("return_input_buffer", ReturnInputBuffer),
    DECLARE_NAPI_METHOD("feed_output_buffer", FeedOutputBuffer)
  };

  status = napi_define_properties(env, exports, 1, desc);

  AH_initialize();

  return exports;

}


NAPI_MODULE(NODE_GYP_MODULE_NAME, Init)

