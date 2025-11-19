#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* createNode(int data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct Node* insert(struct Node *root, int data) {
    if (root == NULL)
        return createNode(data);

    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);

    return root;
}

void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node *root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

void BFS(struct Node *root) {
    if (!root) return;

    struct Node *queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        struct Node *temp = queue[front++];
        printf("%d ", temp->data);

        if (temp->left) queue[rear++] = temp->left;
        if (temp->right) queue[rear++] = temp->right;
    }
}

void DFS(struct Node *root) {
    preorder(root);
}

struct Node* mirror(struct Node *root) {
    if (!root) return NULL;

    struct Node *temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirror(root->left);
    mirror(root->right);

    return root;
}

struct Node* search(struct Node *root, int key) {
    if (!root || root->data == key) return root;
    if (key < root->data) return search(root->left, key);
    return search(root->right, key);
}

struct Node* parent(struct Node *root, int key) {
    if (!root || root->data == key) return NULL;

    if ((root->left && root->left->data == key) ||
        (root->right && root->right->data == key))
        return root;

    if (key < root->data)
        return parent(root->left, key);
    else
        return parent(root->right, key);
}

void children(struct Node *root, int key) {
    struct Node *node = search(root, key);
    if (!node) {
        printf("Node not found.\n");
        return;
    }

    printf("Children of %d: ", key);
    if (node->left) printf("%d ", node->left->data);
    if (node->right) printf("%d ", node->right->data);
    if (!node->left && !node->right) printf("No children");
    printf("\n");
}

void sibling(struct Node *root, int key) {
    struct Node *p = parent(root, key);
    if (!p) {
        printf("Sibling not found (root node has no sibling)\n");
        return;
    }

    if (p->left && p->right) {
        if (p->left->data == key)
            printf("Sibling of %d = %d\n", key, p->right->data);
        else
            printf("Sibling of %d = %d\n", key, p->left->data);
    } else {
        printf("No sibling\n");
    }
}

void grandparent(struct Node *root, int key) {
    struct Node *p = parent(root, key);
    if (!p) {
        printf("No grandparent\n");
        return;
    }

    struct Node *gp = parent(root, p->data);
    if (!gp) {
        printf("No grandparent\n");
        return;
    }

    printf("Grandparent of %d = %d\n", key, gp->data);
}

void uncle(struct Node *root, int key) {
    struct Node *p = parent(root, key);
    if (!p) {
        printf("No uncle\n");
        return;
    }

    struct Node *gp = parent(root, p->data);
    if (!gp) {
        printf("No uncle\n");
        return;
    }

    if (gp->left && gp->right) {
        if (gp->left->data == p->data)
            printf("Uncle of %d = %d\n", key, gp->right->data);
        else
            printf("Uncle of %d = %d\n", key, gp->left->data);
    } else {
        printf("No uncle\n");
    }
}

int main() {
    struct Node *root = NULL;
    int choice, data;

    while (1) {
        printf("\n---- BST MENU ----\n");
        printf("1. Insert\n2. Inorder\n3. Preorder\n4. Postorder\n");
        printf("5. BFS (Level Order)\n6. DFS\n7. Mirror Tree\n");
        printf("8. Children of a node\n9. Sibling of a node\n");
        printf("10. Parent of a node\n11. Grandparent\n12. Uncle\n13. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &data);
                root = insert(root, data);
                break;

            case 2: inorder(root); printf("\n"); break;
            case 3: preorder(root); printf("\n"); break;
            case 4: postorder(root); printf("\n"); break;
            case 5: BFS(root); printf("\n"); break;
            case 6: DFS(root); printf("\n"); break;

            case 7:
                mirror(root);
                printf("Tree mirrored.\n");
                break;

            case 8:
                printf("Enter node: "); scanf("%d", &data);
                children(root, data);
                break;

            case 9:
                printf("Enter node: "); scanf("%d", &data);
                sibling(root, data);
                break;

            case 10:
                printf("Enter node: "); scanf("%d", &data);
                struct Node *p = parent(root, data);
                if (p) printf("Parent = %d\n", p->data);
                else printf("No parent (maybe root?)\n");
                break;

            case 11:
                printf("Enter node: "); scanf("%d", &data);
                grandparent(root, data);
                break;

            case 12:
                printf("Enter node: "); scanf("%d", &data);
                uncle(root, data);
                break;

            case 13:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }
}

