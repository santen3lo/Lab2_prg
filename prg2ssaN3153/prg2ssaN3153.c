#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <time.h>
#include <stdarg.h>
#include <stdint.h>

static int debug_mode = 0;

void init_debug_mode() {
    char *debug_env = getenv("LAB2DEBUG");
    if (debug_env != NULL && strcmp(debug_env, "1") == 0) {
        debug_mode = 1;
        printf("=== РЕЖИМ ОТЛАДКИ АКТИВИРОВАН ===\n");
    }
}
void debug_print(const char *format, ...) {
    if (debug_mode) {
        va_list args;
        va_start(args, format);
        
        vprintf(format, args);
        
        va_end(args);
    }
}

int parse_to_int(char arg[]) {
    int len = strlen(arg);
    int result = 0;
    for (int i = 0; i < len; i++) {
        if (arg[i] >= '0' && arg[i] <= '9'){
            result *= 10;
            result += arg[i] - '0';
        } else {
            return -1;
        }
    }
    return result;
}

uint32_t pierce_arrow(uint32_t **matrix, int rows, int col) {
    if (rows <= 0) return 0;
    
    uint32_t result = matrix[0][col];
    
    for (int i = 1; i < rows; i++) {
        result = ~(result | matrix[i][col]);
    }

    return result;
}

int count_ones(uint32_t num) {
    uint8_t shift = (int)(sizeof(num)*8-8);
    //uint8_t shift = 8;
    uint8_t high_byte = (num >> shift);
    int count = 0;
    
    for (int i = 0; i < 8; i++) {
        count += (high_byte >> i) & 1;
    }
    
    return count;
}

void column_shift(uint32_t **matrix, int rows, int col, int shift) {
    if (shift == 0) return;
    
    if (shift < 0) {
        shift += rows;
    }
    
    if (shift == 0) return;
    
    // Создаем временный массив для столбца
    uint32_t *temp = (uint32_t*)malloc(rows * sizeof(uint32_t));
    if (temp == NULL) {
        printf("Ошибка выделения памяти для временного массива\n");
        return;
    }
    
    // Копируем столбец во временный массив
    for (int i = 0; i < rows; i++) {
        temp[i] = matrix[i][col];
    }
    
    for (int i = 0; i < rows; i++) {
        int new_index = (i + rows - shift) % rows;  // Сдвиг вверх
        matrix[i][col] = temp[new_index];
    }
    
    free(temp);
}

char* read() {
    int capacity = 16, len = 0;
    char *buf = malloc(capacity);
    if (!buf) return NULL;
    
    int c;
    while ((c = getchar()) != EOF && c != '\n') {
        if (len + 1 >= capacity) {
            capacity *= 2;
            char *tmp = realloc(buf, capacity);
            if (!tmp) { free(buf); return NULL; }
            buf = tmp;
        }
        buf[len++] = c;
    }
    buf[len] = '\0';
    
    if (len == 0 && c == EOF) {
        free(buf);
        return NULL;
    }
    
    return buf;
}

void print_spaces(int n) {
    for (int i = 0; i < n; i++) {
        putchar(' ');
    }
}

void print_matrix(uint32_t **matrix, int rows, int col){
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < col; j++) {
            printf("%d", matrix[i][j]);
            if (matrix[i][j]<10) print_spaces(11);
            else if (matrix[i][j]<100) print_spaces(10);
            else if (matrix[i][j]<1000) print_spaces(9);
            else if (matrix[i][j]<10000) print_spaces(8);
            else if (matrix[i][j]<100000) print_spaces(7);
            else if (matrix[i][j]<1000000) print_spaces(6);
            else if (matrix[i][j]<10000000) print_spaces(5);
            else if (matrix[i][j]<100000000) print_spaces(4);
            else if (matrix[i][j]<1000000000) print_spaces(3);
            else print_spaces(2);
        }
        printf("\n");
    }
    
}

int main(int argc, char *argv[]){
    debug_mode = 0;
    init_debug_mode();
    srand(time(NULL));
    int height, width;
    uint32_t **matrix;

    if (argc == 1){
        printf("Ошибка: Вы не ввели размер матрицы\n");
        return 1;
    } else {
        if (argc == 2 || argc > 4) {
            printf("Ошибка: Вы не правильно ввели аргумменты\n");
            return 1;
        } else {
            if (argc == 3) {
                height = parse_to_int(argv[1]);
                width = parse_to_int(argv[2]);
            } else {
                height = parse_to_int(argv[2]);
                width = parse_to_int(argv[3]);
            }

            if (height <= 0) {
                printf("Ошибка: Нельзя использовать %s как количество строк\n", argv[1]);
                return 1;
            }
            if (width <= 0) {
                printf("Ошибка: Нельзя использовать %s как количество столбцов\n", argv[2]);
                return 1;
            }

            matrix = malloc(height * sizeof(uint32_t*));
            if (matrix == NULL) {
                printf("Ошибка выделения памяти\n");
                goto free_matrix;
            }
            for (int i = 0; i < height; i++) {
                matrix[i] = malloc(width * sizeof(uint32_t));
                if (matrix[i] == NULL) {
                    printf("Ошибка выделения памяти\n");
                    for (int j = 0; j < i; j++) {
                        free(matrix[j]);
                    }
                    free(matrix);
                    return 1;
                }
            }

            if (!strcmp("-m", argv[1]) && argc == 4) {
                printf("\nВведите элементы матрицы:\n");
            
                for (int i = 0; i < height; i++) {
                    char *input = read();
                    if (!input) {
                        printf("Ошибка ввода\n");
                        goto free_matrix;
                    }

                    char *ptr = input;
                    int j = 0;

                    while (j < width) {
                        while (*ptr == ' ' || *ptr == '\t' || *ptr == '\n') {
                            ptr++;
                        }

                        if (*ptr == '\0') break;

                        char *end;
                        long num = strtol(ptr, &end, 10);

                        if (ptr == end) {
                            printf("Ошибка: Вы ввели не число\n");
                            goto free_matrix;
                        }

                        if (num < 0 || num > UINT32_MAX) {
                            printf("Ошибка: число %ld не uint32_t\n", num);
                            goto free_matrix;
                        }

                        matrix[i][j] = (uint32_t)num;
                        j++;
                        ptr = end;
                    }
                    // Если строка закончилась раньше, чем набрали width чисел
                    if (j < width) {
                        printf("Ошибка: Вы ввели недостаточно чисел\n");
                        goto free_matrix;
                    }

                    while (*ptr == ' ' || *ptr == '\t') {
                        ptr++;
                    }
                    
                    // Если после width чисел еще что-то есть в строке
                    if (*ptr != '\0' && *ptr != '\n') {
                        // Проверяем, является ли это числом
                        char *test_end;
                        strtol(ptr, &test_end, 10);
                        
                        if (test_end != ptr) {
                            // Да, это число - значит чисел больше, чем width
                            printf("Ошибка: введено слишком много чисел\n");
                            goto free_matrix;
                        } else {
                            // Нет, это не число - значит посторонние символы
                            printf("Ошибка: обнаружены посторонние символы\n");
                            goto free_matrix;
                        }
                    }
                }
            } else if (argc == 3) {
                for (int i = 0; i < height; i++) {
                    for (int j = 0; j < width; j++) {
                        matrix[i][j] = rand() % UINT32_MAX;
                    }
                }
            } else {
                printf("Ошибка: флаг %s не поддеживается\n", argv[2]);
                goto free_matrix;
            }  

            printf("\n");
            print_matrix(matrix, height, width);
            printf("\n");

            for (int i = 0; i < width; i++){
                uint32_t pierce = pierce_arrow(matrix, height, i);
                uint8_t shift = count_ones(pierce) % height;
                debug_print("Столбец %u\t Значение характеристики: %u\t Сдвиг: %u\n", i+1, pierce, shift);
                column_shift(matrix, height, i, shift);
            }
            printf("\n");

            print_matrix(matrix, height, width);
            printf("\n");
            
            free_matrix:
                for (int i = 0; i < height; i++) {
                    free(matrix[i]);
                }
                free(matrix);
                return 1;
        }
    }
    return 0;
}