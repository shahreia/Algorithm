#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    
    Node(int value) {
        data = value;
        left = right = NULL;
    }
};
int findIndex(int inorder[], int start, int end, int value) {
    for (int i = start; i <= end; i++) {
        if (inorder[i] == value)
            return i;
    }
    return -1;
}
Node* buildTree(int inorder[], int preorder[], int start, int end, int& preIndex) {
    if (start > end)
        return NULL;
    int current = preorder[preIndex++];
    Node* node = new Node(current);
    if (start == end)
        return node;
    int inIndex = findIndex(inorder, start, end, current);
    node->left = buildTree(inorder, preorder, start, inIndex - 1, preIndex);
    node->right = buildTree(inorder, preorder, inIndex + 1, end, preIndex);

    return node;
}
void printInorder(Node* root) {
    if (root == NULL) return;
    printInorder(root->left);
    cout << root->data << " ";
    printInorder(root->right);
}
void printPreorder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

int main() {
    int inorder[] = {4, 2, 5, 1, 6, 3};
    int preorder[] = {1, 2, 4, 5, 3, 6};
    int n = 6;
    int preIndex = 0;

    Node* root = buildTree(inorder, preorder, 0, n - 1, preIndex);

    cout << "Inorder: ";
    printInorder(root);
    cout << "\nPreorder: ";
    printPreorder(root);
    cout << endl;

    return 0;
}
