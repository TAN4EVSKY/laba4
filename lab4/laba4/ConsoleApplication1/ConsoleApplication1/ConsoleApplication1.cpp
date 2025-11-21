#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>



// Структура узла дерева
typedef struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Функция создания нового узла
TreeNode* createNode(int value) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode == NULL) {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}


TreeNode* insert(TreeNode* root, int value) {
    if (root == NULL) {
        return createNode(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    }
    else {
        root->right = insert(root->right, value);
    }

    return root;
}

// Функция поиска элемента в дереве
TreeNode* search(TreeNode* root, int value) {
    if (root == NULL || root->data == value) {
        return root;
    }

    if (value < root->data) {
        return search(root->left, value);
    }
    else {
        return search(root->right, value);
    }
}

// Функция подсчета числа вхождений элемента
int countOccurrences(TreeNode* root, int value) {
    if (root == NULL) {
        return 0;
    }

    int count = 0;
    if (root->data == value) {
        count = 1;
    }

    // Поскольку дубликаты запрещены, достаточно простого поиска
    // Но для полноты реализуем обход всего дерева
    count += countOccurrences(root->left, value);
    count += countOccurrences(root->right, value);

    return count;
}

// Функция для получения высоты дерева
int getHeight(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);

    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

// Функция для подсчета количества узлов
int countNodes(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Функция для безопасного ввода целого числа
int safeInputInt(const char* prompt) {
    int value;
    char buffer[100];
    int success = 0;

    while (!success) {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Ошибка ввода!\n");
            continue;
        }

        char* endptr;
        value = strtol(buffer, &endptr, 10);

        if (*endptr != '\n' && *endptr != '\0') {
            while (*endptr != '\0' && isspace(*endptr)) {
                endptr++;
            }
            if (*endptr != '\0') {
                printf("Ошибка: введите целое число!\n");
                continue;
            }
        }

        success = 1;
    }

    return value;
}

// Функция освобождения памяти дерева
void freeTree(TreeNode* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}


void printTreePhotoStyle(TreeNode* root, int level, int isRight) {
    if (root == NULL) {
        return;
    }

    // Сначала выводим правое поддерево
    printTreePhotoStyle(root->right, level + 1, 1);

    // Выводим отступы для текущего уровня
    for (int i = 0; i < level; i++) {
        if (i == level - 1) {
            // На последнем уровне рисуем ветвь
            if (isRight) {
                printf(" Г---");
            }
            else {
                printf(" L---");
            }
        }
        else {
            // Рисуем вертикальные линии для связи уровней
            printf("  !  ");
        }
    }

    // Выводим значение узла
    if (level == 0) {
        printf("%d (корень)\n", root->data);
    }
    else {
        printf("%d\n", root->data);
    }

    // Затем выводим левое поддерево
    printTreePhotoStyle(root->left, level + 1, 0);
}

// Упрощенная версия вывода (более читаемая)
void printTreeSimple(TreeNode* root, int level) {
    if (root == NULL) {
        return;
    }

    // Сначала правое поддерево
    printTreeSimple(root->right, level + 1);

    // Отступы для текущего уровня
    for (int i = 0; i < level; i++) {
        printf("    ");
    }

    // Вывод узла с ветвью
    if (level > 0) {
        printf("L-- ");
    }
    printf("%d\n", root->data);

    // Затем левое поддерево
    printTreeSimple(root->left, level + 1);
}

// Версия с подробными ветвями (максимально похоже на фото)
void printTreeDetailed(TreeNode* root, int level, char* corner) {
    if (root == NULL) {
        return;
    }

    // Правое поддерево
    char rightCorner[10];
    strcpy(rightCorner, "Г---");
    printTreeDetailed(root->right, level + 1, rightCorner);

    // Вывод текущего узла
    for (int i = 0; i < level; i++) {
        if (i == level - 1) {
            printf("%s", corner);
        }
        else {
            printf("    ");
        }
    }

    if (level == 0) {
        printf("%d\n", root->data);
    }
    else {
        printf("%d\n", root->data);
    }

    // Левое поддерево
    char leftCorner[10];
    strcpy(leftCorner, "L---");
    printTreeDetailed(root->left, level + 1, leftCorner);
}

// Функция для вывода скобочной структуры дерева
void printTreeBracket(TreeNode* root) {
    if (root == NULL) {
        printf("-");
        return;
    }

    printf("%d", root->data);
    if (root->left != NULL || root->right != NULL) {
        printf("(");
        printTreeBracket(root->left);
        printf(",");
        printTreeBracket(root->right);
        printf(")");
    }
}

// Демонстрация работы
int main() {
    setlocale(LC_ALL, "Russian");

    TreeNode* root = NULL;
    int choice, value;

    printf("=== БИНАРНОЕ ДЕРЕВО ПОИСКА ===\n");

    // Создание начального дерева
    printf("\nСоздание начального дерева...\n");
    int initialValues[] = { 100, 50, 150, 25, 75, 125, 175 };
    int initialCount = sizeof(initialValues) / sizeof(initialValues[0]);

    for (int i = 0; i < initialCount; i++) {
        root = insert(root, initialValues[i]);
    }

    printf("Начальное дерево создано с %d элементами.\n", initialCount);

    do {
        printf("\n=== МЕНЮ ===\n");
        printf("1. Добавить элемент в дерево\n");
        printf("2. Найти элемент в дереве\n");
        printf("3. Подсчитать число вхождений элемента\n");
        printf("4. Показать дерево (все виды отображения)\n");
        printf("5. Информация о дереве\n");
        printf("6. Добавить несколько случайных элементов\n");
        printf("7. Очистить дерево и создать новое\n");
        printf("0. Выход\n");
        printf("Выбор: ");

        choice = safeInputInt("");

        switch (choice) {
        case 1: {
            value = safeInputInt("Введите значение для добавления: ");
            root = insert(root, value);
            printf("Элемент %d добавлен в дерево.\n", value);
            break;
        }

        case 2: {
            value = safeInputInt("Введите значение для поиска: ");
            TreeNode* result = search(root, value);
            if (result != NULL) {
                printf("Элемент %d найден в дереве.\n", value);
                printf("Высота дерева: %d\n", getHeight(root) - 1);
            }
            else {
                printf("Элемент %d не найден в дереве.\n", value);
            }
            break;
        }

        case 3: {
            value = safeInputInt("Введите значение для подсчета: ");
            int count = countOccurrences(root, value);
            printf("Элемент %d встречается %d раз(а) в дереве.\n", value, count);
            break;
        }

        case 4: {
            printf("\n=== ГРАФИЧЕСКОЕ ПРЕДСТАВЛЕНИЕ ДЕРЕВА ===\n");

            printf("\n1. ДЕТАЛИЗИРОВАННЫЙ ВИД (с ветвями):\n");
            printf("====================================\n");
            printTreePhotoStyle(root, 0, 0);

            printf("\n2. ПРОСТОЙ ВИД:\n");
            printf("=============================\n");
            printTreeSimple(root, 0);
            break;
        }

        case 5: {
            printf("\n=== ИНФОРМАЦИЯ О ДЕРЕВЕ ===\n");
            printf("Количество узлов: %d\n", countNodes(root));
            printf("Высота дерева: %d\n", getHeight(root));

            int leftHeight = getHeight(root->left);
            int rightHeight = getHeight(root->right);
            int balance = leftHeight - rightHeight;
            printf("Высота левого поддерева: %d\n", leftHeight);
            printf("Высота правого поддерева: %d\n", rightHeight);
            printf("Разница высот поддеревьев: %d\n", abs(balance));
            printf("Сбалансированность: %s\n", (abs(balance) <= 1) ? "да" : "нет");

            printf("\nСтруктура дерева (упрощенный вид):\n");
            printf("---------------------------------\n");
            printTreeSimple(root, 0);
            break;
        }

        case 6: {
            int count = safeInputInt("Сколько случайных элементов добавить? ");
            int maxValue = safeInputInt("Максимальное значение? ");

            printf("Добавление %d случайных элементов...\n", count);
            for (int i = 0; i < count; i++) {
                int randomValue = rand() % maxValue; // +1 чтобы избежать 0
                printf("Добавляем: %d\n", randomValue);
                root = insert(root, randomValue);
            }
            printf("Готово! Новое дерево:\n");
            printTreeSimple(root, 0);
            break;
        }

        case 7: {
            printf("Очистка текущего дерева...\n");
            freeTree(root);
            root = NULL;

            printf("Создание нового дерева...\n");
            int newValues[] = { 100, 50, 150, 25, 75, 125, 175 };
            int newCount = sizeof(newValues) / sizeof(newValues[0]);

            for (int i = 0; i < newCount; i++) {
                root = insert(root, newValues[i]);
            }
            printf("Новое дерево создано с %d элементами.\n", newCount);
            printTreeSimple(root, 0);
            break;
        }

        case 0: {
            printf("Выход из программы.\n");
            break;
        }

        default: {
            printf("Неверный выбор! Попробуйте снова.\n");
            break;
        }
        }

    } while (choice != 0);

    // Освобождение памяти
    freeTree(root);

    printf("\n=== АНАЛИЗ СЛОЖНОСТИ ===\n");
    printf("Сложность операции поиска в бинарном дереве поиска:\n");
    printf("- Средний случай: O(log n)\n");
    printf("- Худший случай: O(n) - когда дерево вырождается в список\n");
    printf("- Лучший случай: O(1) - искомый элемент в корне\n");
    printf("\nФакторы, влияющие на сложность:\n");
    printf("1. Сбалансированность дерева\n");
    printf("2. Высота дерева\n");
    printf("3. Распределение данных\n");
    return 0;
}

