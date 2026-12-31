#include <stdio.h>
#include <math.h>
#include <string.h>

#define NAME_NUMBER 10

int group_number = 80;
int variant_number = 19;

void check_sqrt(int group) {
    double root = sqrt(group);
    size_t name_len = strlen("Vladislava");

    if (root > name_len) {
        printf("Результат: %.2fs\n", root + name_len);
    } else if (root < name_len) {
        printf("Результат: %.2fn\n", root * name_len);
    } else {
        printf("Результат: %.2fs, %.2fn\n", root + name_len, root * name_len);
    }
}

int main() {
    printf("Мій номер за журналом %d. Його Cos = %f\n", variant_number, cos(variant_number));

    char name[] = "Владислава";
    printf("Група: %d, Варіант: %d, Ім'я: %s\n", group_number, variant_number, name);

    double prod = variant_number * 3.14;
    int prod_int = (int)prod;
    printf("Добуток = %.2f, Конвертований = %d\n", prod, prod_int);

    int start = variant_number + NAME_NUMBER;
    int sum = 0;
    for (int i = start; i >= 1; i--) {
        sum += i;
    }
    printf("Кількість літер у повному імені (NAME_NUMBER): %d\n", NAME_NUMBER);
    printf("Номер за журналом: %d\n", variant_number);
    printf("Сума усіх чисел від 1 до суми %d: %d\n", start, sum);

    check_sqrt(group_number);

    int input_group;
    printf("Введіть номер групи: ");
    scanf("%d", &input_group);

    switch (input_group) {
        case 92: case 93: case 94: case 95:
        case 96: case 97: case 98: case 99:
            printf("Студенти групи %d навчаються на I курсі.\n", input_group);
            break;
        case 87: case 88: case 89: case 90: case 91:
            printf("Студенти групи %d навчаються на II курсі.\n", input_group);
            break;
        case 81: case 82: case 83: case 84: case 85: case 86:
            printf("Студенти групи %d навчаються на III курсі.\n", input_group);
            break;
        case 75: case 76: case 77: case 78: case 79: case 80:
            printf("Студенти групи %d навчаються на IV курсі.\n", input_group);
            break;
        default:
            printf("Групу %d не знайдено у списку.\n", input_group);
            break;
    }

    return 0;
}
