#ifndef AUDIO_HANDLER
#define AUDIO_HANDLER


void AH_initialize ();

void AH_fillInputBuffer ();

void AH_resetInputBuffer(void* data, size_t* byte_length);

void AH_feedOutputBuffer(void* data, size_t* byte_length);

void AH_terminate ();


#endif