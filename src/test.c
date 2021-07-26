#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
// #include "audio_handler.h"

#include <portaudio.h>

// int main() {
//     printf("PA init test.\n");

//     pthread_t in_th;
//     printf("Creating audio thread.\n");
//     pthread_create(&in_th, NULL, (void *) AH_initialize, NULL);

//     sleep(10);

//     AH_terminate();

//     return 0;

// }


int main () 
{

    printf("Initializing portaudio\n");
    Pa_Initialize();

    for (int i = 0; i < 10; ++i)
    {
        PaHostApiIndex hostApi = Pa_GetDefaultHostApi();
        const PaHostApiInfo* hostApiInfo = Pa_GetHostApiInfo(hostApi);

        printf("Default input id: %i\n", hostApiInfo->defaultInputDevice);

        sleep(2);
    }

    Pa_Terminate();

    return 0;

}