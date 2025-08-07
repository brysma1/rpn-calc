#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _numbers {
    double  *array;
    uint32_t length;
    uint32_t capacity;
} Numbers;

#define DEFAULT_STACK_CAPACITY 1024

int main(void) {
    Numbers numbers      = {0};
    char   *input_buffer = malloc(1024 * sizeof *input_buffer);
    char   *invalid_string;

    numbers.capacity = DEFAULT_STACK_CAPACITY;
    numbers.array    = malloc(numbers.capacity * sizeof *numbers.array);

    while (1) {
        printf("> ");
        scanf("%1023s", input_buffer);

        if (!isdigit(*input_buffer)) {
            uint32_t i;
            double   x, y;
            switch (*input_buffer) {
            case '/':
                if (numbers.length < 2) {
                    printf("Not enough values in stack to operate over\n");
                    break;
                }

                if (numbers.array[numbers.length - 2] == 0.0f) {
                    printf("Division by zero is not defined\n");
                    break;
                }

                x = numbers.array[--numbers.length];
                y = numbers.array[--numbers.length];

                numbers.array[numbers.length++] = x / y;

                printf("%lf\n", numbers.array[numbers.length - 1]);
                break;

            case '+':
                if (numbers.length < 2) {
                    printf("Not enough values in stack to operate over\n");
                    break;
                }
                x = numbers.array[--numbers.length];
                y = numbers.array[--numbers.length];

                numbers.array[numbers.length++] = x + y;

                printf("%lf\n", numbers.array[numbers.length - 1]);
                break;

            case '*':
                if (numbers.length < 2) {
                    printf("Not enough values in stack to operate over\n");
                    break;
                }
                x = numbers.array[--numbers.length];
                y = numbers.array[--numbers.length];

                numbers.array[numbers.length++] = x * y;

                printf("%lf\n", numbers.array[numbers.length - 1]);
                break;

            case '-':
                if (numbers.length < 2) {
                    printf("Not enough values in stack to operate over\n");
                    break;
                }
                x = numbers.array[--numbers.length];
                y = numbers.array[--numbers.length];

                numbers.array[numbers.length++] = x - y;

                printf("%lf\n", numbers.array[numbers.length - 1]);
                break;

            case 'q':
                goto exit;

            case 's':
                for (i = 0; i < numbers.length; i++) {
                    printf("%4d : %lf\n", i, numbers.array[i]);
                }
                break;

            case 'h':
                printf(" '/' '*' '-' '+' : Mathematical Operators\n");
                printf(" 'p' : Removes an element from the stack\n");
                printf(" 'x' : Flushes the stack\n");
                printf(" 'h' : Prints this message\n");
                printf(" 's' : Prints the number stack\n");
                printf(" 'q' : Exists the program\n");
                break;

            case 'p':
                if (numbers.length) {
                    numbers.length--;
                }
                break;

            case 'x':
                numbers.length = 0;
                break;

            default:
                printf("Please input a valid operator, input 'h' for help\n");
            }
            goto clean;
        }

        if (numbers.length == numbers.capacity) {
            printf("Stack full, please operate over the values\n");
            goto clean;
        }

        numbers.array[numbers.length++] = strtod(input_buffer, &invalid_string);

        if (*invalid_string) {
            printf("Not all input was valid, ignored: %s\n", invalid_string);
        }
    clean:
        memset(input_buffer, 0, 1024);
        invalid_string = 0;
    }
exit:
    free(input_buffer);
    return 0;
}
