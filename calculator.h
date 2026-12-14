#ifndef CALCULATOR_H
#define CALCULATOR_H

// 推定1RM（最大挙上重量）を計算する関数
double calculate_1rm(double weight, int reps);

// 総負荷量（ボリューム）を計算する関数
double calculate_volume(double weight, int reps, int sets);

#endif
