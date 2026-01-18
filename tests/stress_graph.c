#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "poly_c_api.h"
#include <windows.h> // For Sleep and CreateThread

// Global Graph Handle
void* g_graph = NULL;
volatile int g_running = 1;

// Pseudo-Audio Thread
DWORD WINAPI audio_thread(LPVOID lpParam) {
    printf("[Audio] Thread Started.\n");
    int i = 0;
    while (g_running) {
        poly_process_graph(g_graph, 256);
        // Simulate ~5ms block time
        Sleep(5);
        if (i++ % 100 == 0) printf(".");
    }
    return 0;
}

// User Interface / Chaos Thread
DWORD WINAPI chaos_thread(LPVOID lpParam) {
    printf("[Chaos] Thread Started. Mutating graph...\n");
    
    // Create some nodes
    void* osc1 = poly_add_oscillator(g_graph, 440.0f);
    void* osc2 = poly_add_oscillator(g_graph, 220.0f);
    void* flt = poly_add_filter(g_graph, 0, 1000.0f, 1.0f);
    void* out = poly_add_filter(g_graph, 0, 0.0f, 0.0f); // dummy sink
    
    while (g_running) {
        // Randomly connect/disconnect
        int r = rand() % 3;
        if (r == 0) {
            poly_connect(g_graph, osc1, 0, flt, 0);
        } else if (r == 1) {
            poly_connect(g_graph, osc2, 0, flt, 0);
        } else {
            poly_connect(g_graph, flt, 0, out, 0);
        }
        
        Sleep(2); // Mutate faster than audio!
    }
    return 0;
}

int main() {
    printf("Starting Stress Test (Production Readiness Check)...\n");
    
    g_graph = poly_create_graph(44100, 100);
    
    HANDLE hAudio = CreateThread(NULL, 0, audio_thread, NULL, 0, NULL);
    HANDLE hChaos = CreateThread(NULL, 0, chaos_thread, NULL, 0, NULL);
    
    printf("Running for 5 seconds...\n");
    Sleep(5000);
    
    g_running = 0;
    WaitForSingleObject(hAudio, INFINITE);
    WaitForSingleObject(hChaos, INFINITE);
    
    poly_destroy_graph(g_graph);
    
    printf("\nTest Passed! No crashes despite heavy mutation.\n");
    return 0;
}
