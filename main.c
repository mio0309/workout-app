#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "workouts.csv"
#define MAX_LINE 256

// 1回の筋トレ記録を表す構造体
typedef struct {
    char date[16];      // 日付 (YYYY-MM-DD)
    char exercise[64];  // 種目名
    double weight;      // 重量 (kg)
    int reps;           // 回数
    int sets;           // セット数
} WorkoutLog;

// 末尾の改行コードを取り除く安全処理
void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// 安全に文字列を読み取る関数
void input_string(const char *prompt, char *buffer, size_t size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) != NULL) {
            trim_newline(buffer);
            if (strlen(buffer) > 0) {
                return;
            }
        }
        printf("エラー: 1文字以上入力してください。\n");
    }
}

// 安全に小数（重量）を読み取る関数
double input_double(const char *prompt) {
    char buf[64];
    char *endptr;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) != NULL) {
            trim_newline(buf);
            if (strlen(buf) > 0) {
                double val = strtod(buf, &endptr);
                if (*endptr == '\0' && val > 0) {
                    return val;
                }
            }
        }
        printf("エラー: 正しい正の数値（例: 60.5）を入力してください。\n");
    }
}

// 安全に整数（回数・セット数）を読み取る関数
int input_int(const char *prompt) {
    char buf[64];
    char *endptr;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) != NULL) {
            trim_newline(buf);
            if (strlen(buf) > 0) {
                long val = strtol(buf, &endptr, 10);
                if (*endptr == '\0' && val > 0) {
                    return (int)val;
                }
            }
        }
        printf("エラー: 正しい正の整数（例: 10）を入力してください。\n");
    }
}

// 記録を追加してCSVファイルに保存する関数
void add_workout(void) {
    WorkoutLog log;
    printf("\n--- 新規トレーニング記録の登録 ---\n");
    input_string("日付 (例: 2026-12-14): ", log.date, sizeof(log.date));
    input_string("種目 (例: スクワット): ", log.exercise, sizeof(log.exercise));
    log.weight = input_double("重量 (kg): ");
    log.reps   = input_int("回数 (reps): ");
    log.sets   = input_int("セット数 (sets): ");

    // CSVファイルに追記モード("a")で書き込む
    FILE *fp = fopen(FILENAME, "a");
    if (fp == NULL) {
        perror("ファイルを開けませんでした");
        return;
    }
    fprintf(fp, "%s,%s,%.1f,%d,%d\n", log.date, log.exercise, log.weight, log.reps, log.sets);
    fclose(fp);

    double volume = log.weight * log.reps * log.sets;
    printf("保存しました！（総負荷量: %.1f kg）\n", volume);
}

// CSVファイルから過去の記録を読み込んで一覧表示する関数
void list_workouts(void) {
    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("\nまだ記録がありません。まずは「1」から記録を登録してください。\n");
        return;
    }

    char line[MAX_LINE];
    WorkoutLog log;
    int count = 0;

    printf("\n================ トレーニング履歴 ================\n");
    printf("%-12s | %-18s | %7s | %4s | %4s | %9s\n",
           "日付", "種目", "重量", "回数", "セット", "総負荷量");
    printf("--------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        trim_newline(line);
        // カンマ区切りでデータを分解して構造体に格納
        if (sscanf(line, "%15[^,],%63[^,],%lf,%d,%d",
                   log.date, log.exercise, &log.weight, &log.reps, &log.sets) == 5) {
            double volume = log.weight * log.reps * log.sets;
            printf("%-12s | %-18s | %5.1fkg | %3d回 | %3dset | %7.1fkg\n",
                   log.date, log.exercise, log.weight, log.reps, log.sets, volume);
            count++;
        }
    }
    fclose(fp);

    if (count == 0) {
        printf("記録データが空です。\n");
    }
    printf("==================================================\n");
}

int main(void) {
    while (1) {
        printf("\n=== 筋トレデータ管理システム ===\n");
        printf("1. トレーニングを記録する\n");
        printf("2. 過去の記録を一覧表示する\n");
        printf("0. 終了する\n");

        char buf[32];
        printf("メニュー番号を選択してください > ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) break;
        trim_newline(buf);

        if (strcmp(buf, "1") == 0) {
            add_workout();
        } else if (strcmp(buf, "2") == 0) {
            list_workouts();
        } else if (strcmp(buf, "0") == 0) {
            printf("アプリを終了します。お疲れ様でした！\n");
            break;
        } else {
            printf("0, 1, 2 のいずれかを入力してください。\n");
        }
    }
    return 0;
}
