
typedef struct
{
    int frames_free, frames_used;
    char *data, *cursor;
} 
AudioBuffer;

AbError Ab_Init(AudioBuffer* ab, int size)
{
    ab->lock = 0;
    ab->bytes_free = size;
    ab->data = (void *) malloc(size);
}

AbError Ab_Read(void* data, AudioBuffer* ab)
{   
    
}

AbError Ab_Write(void* data, AudioBuffer* ab)
{

    memcpy(ab->cursor, data, sizeof(data));
}