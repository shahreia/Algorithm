#include <iostream>
using namespace std;
int findIndex(int inorder[], int start, int end, int value) {
    for (int i = start; i <= end; i++) {
        if (inorder[i] == value)
            return i;
    }
    return -1;
}
void printPostorder(int inorder[], int preorder[], int inStart, int inEnd, int& preIndex) {
    if (inStart > inEnd)
        return;

    int rootValue = preorder[preIndex++];          
    int rootIndex = findIndex(inorder, inStart, inEnd, rootValue);  
    printPostorder(inorder, preorder, inStart, rootIndex - 1, preIndex);
    printPostorder(inorder, preorder, rootIndex + 1, inEnd, preIndex);
    cout << rootValue << " ";
}

int main() {
    int inorder[] = {4, 2, 5, 1, 6, 3};
    int preorder[] = {1, 2, 4, 5, 3, 6};
    int n = 6;
    int preIndex = 0;

    cout << "Postorder: ";
    printPostorder(inorder, preorder, 0, n - 1, preIndex);
    cout << endl;

    return 0;
}
