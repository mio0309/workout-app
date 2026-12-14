#include "calculator.h"

// Epley式による推定1RMの算出
double calculate_1rm(double weight, int reps) {
    if (weight <= 0.0 || reps <= 0) {
        return 0.0;
    }
    if (reps == 1) {
        return weight;
    }
    return weight * (1.0 + (double)reps / 30.0);
}

// 総負荷量（重量 × 回数 × セット数）の算出
double calculate_volume(double weight, int reps, int sets) {
    if (weight <= 0.0 || reps <= 0 || sets <= 0) {
        return 0.0;
    }
    return weight * reps * sets;
}
