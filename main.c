#include <stdio.h>
#include <stdlib.h>
#include "project.h"

int main(void)
{
    GpsConfig config;
    GpsSignal signal;
    AcquisitionResult result;

    // Step 1: Read input configuration
    if (!read_config("data/sample_input.txt", &config))
    {
        printf("Error: Unable to read input configuration.\n");
        return EXIT_FAILURE;
    }

    printf("GPS Signal Processing Simulator\n");
    printf("--------------------------------\n");

    // Step 2: Generate GPS C/A code
    if (!generate_ca_code(config.prn, signal.ca_code))
    {
        printf("Error: Unsupported PRN number.\n");
        return EXIT_FAILURE;
    }

    printf("PRN code generated successfully.\n");

    // Step 3: Generate GPS baseband signal
    generate_signal(&config, &signal);

    printf("GPS signal generated successfully.\n");

    // Step 4: Perform signal acquisition
    acquire_signal(&config, &signal, &result);

    printf("Signal acquisition completed.\n");

    // Step 5: Display results
    printf("\nAcquisition Results\n");
    printf("-------------------\n");

    printf("PRN Number: %d\n", config.prn);

    printf("Detection Status: %s\n",
           result.detected ? "ACQUIRED" : "NOT ACQUIRED");

    printf("Estimated Code Phase: %d chips\n",
           result.code_phase);

    printf("Estimated Doppler: %.0f Hz\n",
           result.doppler_hz);

    printf("Correlation Power: %.2f\n",
           result.correlation_power);

    // Step 6: Save results to output file
    print_result(&config, &result,
                 "output/sample_output.txt");

    printf("\nResults saved successfully.\n");

    return EXIT_SUCCESS;
}
