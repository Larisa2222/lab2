#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int key;
    int height;
    struct Node* left;
    struct Node* right;
} Node;

// Высота узла (для NULL = 0)
int height(Node* n) {
    return n ? n->height : 0;
}

#ifdef max
#undef max
#endif

int max(int a, int b) {
    return (a > b) ? a : b;
}

//создание узла
Node* createNode(int key) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->height = 1;          //тк лист
    node->left = NULL;
    node->right = NULL;
    return node;
}

//правый поворот
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x; //новый корень поддерева
}

//левый поворот
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y; //новый корень поддерева
}

//баланс-фактор узла
int getBalance(Node* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

Node* balance(Node* node) {
    if (!node) return NULL;

    int bf = getBalance(node);

    //Left-Left
    if (bf > 1 && getBalance(node->left) >= 0)
        return rightRotate(node);

    //Left-Right
    if (bf > 1 && getBalance(node->left) < 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    //Right-Right
    if (bf < -1 && getBalance(node->right) <= 0)
        return leftRotate(node);

    //Right-Left
    if (bf < -1 && getBalance(node->right) > 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

Node* insertNode(Node* node, int key) {
    if (node == NULL)//дерево изначально пустое
        return createNode(key);

    if (key < node->key)
        node->left = insertNode(node->left, key);
    else if (key > node->key)
        node->right = insertNode(node->right, key);
    else
        return node; //пропуск дубликата

    //обновление высоты и балансировка
    node->height = 1 + max(height(node->left), height(node->right));
    return balance(node);
}

/* Удаление минимального узла из поддерева. */
Node* detachMin(Node* node, Node** minNode) {
    if (!node->left) {
        *minNode = node;
        return node->right;
    }

    node->left = detachMin(node->left, minNode);
    node->height = 1 + max(height(node->left), height(node->right));
    return balance(node);
}

Node* deleteNode(Node* node, int key) {
    if (node == NULL) {
        return NULL;
    }

    if (key < node->key) {
        node->left = deleteNode(node->left, key);
    }
    else if (key > node->key) {
        node->right = deleteNode(node->right, key);
    }
    else {
        if (node->left == NULL || node->right == NULL) { //1 или 0 потомков
            Node* temp = node->left ? node->left : node->right;

            if (temp == NULL) { //0 потомков
                free(node);
                return NULL;
            }
            else { //1 потомок
                free(node);
                return temp;
            }
        }
        else { //2 потомка
            Node* temp = NULL;
            Node* right = detachMin(node->right, &temp);

            temp->left = node->left;
            temp->right = right;
            free(node);
            node = temp;
        }
    }

    //обновление высоты и балансировка
    node->height = 1 + max(height(node->left), height(node->right));
    return balance(node);
}

int existsNode(Node* node, int key) {
    if (node == NULL) {
        return 0;
    }

    if (key < node->key) {
        return existsNode(node->left, key);
    }
    else if (key > node->key) {
        return existsNode(node->right, key);
    }
    else {
        return 1;
    }
}

int nextNode(Node* node, int key, int* result) {
    Node* ans = NULL;

    while (node) {
        if (key < node->key) {
            ans = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }

    if (ans) {
        *result = ans->key;
        return 1;
    }
    return 0;
}

int prevNode(Node* node, int key, int* result) {
    Node* ans = NULL;

    while (node) {
        if (key > node->key) {
            ans = node;
            node = node->right;
        }
        else {
            node = node->left;
        }
    }

    if (ans) {
        *result = ans->key;
        return 1;
    }
    return 0;
}

void freeTree(Node* root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main(void) {
    Node* root = NULL;
    char cmd[32];
    int x;

    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "INSERT") == 0) {
            if (scanf("%d", &x) != 1) break;
            root = insertNode(root, x);
        }
        else if (strcmp(cmd, "DELETE") == 0) {
            if (scanf("%d", &x) != 1) break;
            root = deleteNode(root, x);
        }
        else if (strcmp(cmd, "EXISTS") == 0) {
            if (scanf("%d", &x) != 1) break;
            printf("%s\n", existsNode(root, x) ? "true" : "false");
        }
        else if (strcmp(cmd, "NEXT") == 0) {
            if (scanf("%d", &x) != 1) break;
            int res;
            if (nextNode(root, x, &res))
                printf("%d\n", res);
            else
                printf("none\n");
        }
        else if (strcmp(cmd, "PREV") == 0) {
            if (scanf("%d", &x) != 1) break;
            int res;
            if (prevNode(root, x, &res))
                printf("%d\n", res);
            else
                printf("none\n");
        }
    }

    freeTree(root);
    return 0;
}
