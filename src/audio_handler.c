#include <time.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <portaudio.h>

#include "audio_handler.h"
#include "frame_buffer.h"

bool sys_on;

bool recording = false;
int write_to_o_buff = 0;
bool initialized = false;

frame_buffer inputFrameBuffer;
frame_buffer outputFrameBuffer;

typedef short SAMPLE;

static int min_int (int a, int b) {
    return (a < b) ? a : b;
}

#define SAMPLE_RATE  (16000)
#define BUFFER_mSECS    (30)
#define FRAMES_PER_BUFFER (160 * (BUFFER_mSECS/10))


/* input -> inputFrameBuffer */
static int input_callback( const void* input, 
                           void* output, 
                           unsigned long framesPerBuffer, 
                           const PaStreamCallbackTimeInfo* timeInfo,
                           PaStreamCallbackFlags statusFlags, 
                           void* frameBuffer )
{
    (void) output;
    char *i_buf = (char *) input;
    frame_buffer* fb = (frame_buffer*) frameBuffer;

    if (!recording) {
        rewrite_frames_fb( fb,
                           i_buf,
                           framesPerBuffer*sizeof(SAMPLE) );
    } else {
        rewrite_frames_fb( fb, 
                           i_buf,
                           framesPerBuffer*sizeof(SAMPLE) );
    }

    return paContinue;

}


/* outputFrameBuffer -> output */
static int output_callback( const void *input, 
                            void* output,
                            unsigned long framesPerBuffer, 
                            const PaStreamCallbackTimeInfo* timeInfo, 
                            PaStreamCallbackFlags statusFlags, 
                            void* frameBuffer )
{

    (void) input;
    char* o_buf = (char *) output;
    frame_buffer* fb = (frame_buffer*) frameBuffer;

    if (write_to_o_buff == 0) {

        write_to_o_buff = 2;

        if (fb->frames_used > 0) {

            int frames_to_read = min_int( framesPerBuffer, 
                                          fb->frames_used );

            /* read each frame in outputFrameBuffer and write to output */
            for (int i = 0; i < frames_to_read; i++) {
                *((SAMPLE *)o_buf) = *((SAMPLE *) read_frame_at_cursor_fb(fb));
                o_buf += sizeof(SAMPLE);
            }

        } else {
            *((SAMPLE *)o_buf) = 0;
        }

        write_to_o_buff = 0;

    }

    return paContinue;
}


static void setParameters( PaDeviceIndex device,
                           PaStreamParameters* parameters )
{
    parameters->device = Pa_GetDefaultInputDevice();
    parameters->channelCount = 1;
    parameters->hostApiSpecificStreamInfo = NULL;
    parameters->suggestedLatency = Pa_GetDeviceInfo(device)->defaultHighInputLatency;
}


static PaError set_stream( int type, // 0 = input, 1 = output
                           PaStream* stream,
                           PaDeviceIndex device,
                           PaStreamCallback* callback, 
                           void* frameBuffer )
{
    PaError err;
    PaStreamParameters streamParameters;

    setParameters(device, &streamParameters);

    if (type == 0) {
        err = Pa_OpenStream( &stream,
                             NULL,
                             &streamParameters,
                             SAMPLE_RATE, 
                             FRAMES_PER_BUFFER,
                             paClipOff,
                             callback,
                             frameBuffer );
    } else {
        err = Pa_OpenStream( &stream,
                             &streamParameters,
                             NULL,
                             SAMPLE_RATE, 
                             FRAMES_PER_BUFFER,
                             paClipOff,
                             callback,
                             frameBuffer );
    }
    if (err != paNoError) return err;

    err = Pa_StartStream(stream);
    
    return err;
}


void AH_initialize() 
{
    PaError err = paNoError;

    PaDeviceIndex inputDevice;
    PaDeviceIndex outputDevice;
    PaDeviceIndex defaultOutputDevice;
    PaDeviceIndex defaultInputDevice;

    PaStream* inputStream = NULL;
    PaStream* outputStream = NULL;

    init_fb(&inputFrameBuffer);
    init_fb(&outputFrameBuffer);

    sys_on = true;

    while (sys_on) {

        Pa_Initialize();

        defaultInputDevice = Pa_GetDefaultInputDevice();
        defaultOutputDevice = Pa_GetDefaultOutputDevice();
        printf("Input: %i, Output: %i\n", defaultInputDevice, defaultOutputDevice);

        if (inputDevice != defaultInputDevice) {
            inputDevice = defaultInputDevice;
            err = set_stream( 0,
                              inputStream,
                              inputDevice,
                              &input_callback,
                              &inputFrameBuffer );
        }

        if (outputDevice != defaultOutputDevice) {
            outputDevice = defaultOutputDevice;
            err = set_stream( 1,
                              outputStream,
                              outputDevice,
                              &output_callback,
                              &outputFrameBuffer );
        }

        sleep(1);

    }

    Pa_AbortStream(inputStream);
    Pa_AbortStream(outputStream);

    delete_fb(&inputFrameBuffer);
    delete_fb(&outputFrameBuffer);

    Pa_Terminate();
    initialized = false;

}

void AH_terminate()
{
    printf("Terminating PA\n");
    sys_on = false;

    while(initialized) {
        struct timespec t;
        t.tv_sec = 0;
        t.tv_nsec = 5000;
        nanosleep(&t, &t);
    }

}


void AH_fillInputBuffer()
{
    recording = true;
}


void AH_resetInputBuffer(void* data, size_t* byte_length)
{   
    size_t len = sizeof(inputFrameBuffer.data);
    char audioData[len];
    data = audioData; // points to 0th el of audioData
    byte_length = &len;

    for(int i = 0; i < (int) len; i++) {
      audioData[i] = inputFrameBuffer.data[i];
    }

    recording = false;
    clear_fb(&inputFrameBuffer);
}


void AH_feedOutputBuffer(void* data, size_t* byte_length) 
{

    // can't intert into buffer while it's being read from
    while (write_to_o_buff == 2) {
        struct timespec t;
        t.tv_sec = 0;
        t.tv_nsec = 5000;
        nanosleep(&t, &t);
    }

    write_to_o_buff = 1;
    insert_frames_fb(&outputFrameBuffer, data, (int) &byte_length);
    write_to_o_buff = 0;

}


