#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Function to get the last number from the file.
// Returns 2 when the file does not exist or is empty, so the caller
// can start appending primes from the beginning of the sequence.
int getLastNumberFromFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return 2;
    }

    int number = 2;
    int value;
    while (fscanf(file, "%d", &value) == 1) {
        number = value;
    }

    if (ferror(file)) {
        fclose(file);
        return 2;
    }

    fclose(file);
    return number;
}

// Function to find all prime numbers up to a certain limit using the
// Sieve of Eratosthenes.
void sieveOfEratosthenes(long long limit, bool* isPrime) {
    for (long long i = 0; i <= limit; i++) {
        isPrime[i] = true;
    }
    isPrime[0] = isPrime[1] = false;

    for (long long p = 2; p * p <= limit; p++) {
        if (isPrime[p]) {
            for (long long i = p * p; i <= limit; i += p) {
                isPrime[i] = false;
            }
        }
    }
}

int main() {
    const char* filename = getenv("PRIMES_FILE_PATH");
    if (filename == NULL) {
        filename = "../docs/primes.txt";  // Default path if the environment variable is not set
    }

    int lastNumber = getLastNumberFromFile(filename);
    long long start = (long long)lastNumber + 1;
    long long loopLength = 1000000000LL;  // Number of numbers to check for primality
    long long limit = start + loopLength;

    // Allocate memory for the boolean array that indicates whether the number is prime
    bool* isPrime = malloc((size_t)(limit + 1) * sizeof(bool));
    if (isPrime == NULL) {
        printf("Insufficient memory.\n");
        return 1;
    }

    // Find all prime numbers up to the limit
    sieveOfEratosthenes(limit, isPrime);

    // Open the file to add the new prime numbers
    FILE* file = fopen(filename, "a");
    if (file == NULL) {
        printf("Could not open the file %s\n", filename);
        free(isPrime);
        return 1;
    }

    // Write the prime numbers to the file
    for (long long i = start; i <= limit; i++) {
        if (isPrime[i]) {
            fprintf(file, "%lld\n", i);
        }
    }

    fclose(file);
    free(isPrime);

    return 0;
}
