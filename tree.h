// ================= tree.h  -  BINARY SEARCH TREE (BST) and AVL TREE =================
#pragma once
#include "json.h"

struct treeNode {
    int value;
    int height;
    treeNode* left;
    treeNode* right;
};

treeNode* root = NULL;
bool avlMode = true;

// ================= SMALL HELPERS =================
treeNode* createTreeNode(int value) {
    treeNode* temp = new treeNode;
    temp->value = value;
    temp->height = 1;
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}

int maxOf(int a, int b) {
    if (a > b) return a;
    return b;
}

int getHeight(treeNode* n) {
    if (n == NULL) return 0;
    return n->height;
}

int updateHeights(treeNode* n) {
    if (n == NULL) return 0;
    int leftHeight = updateHeights(n->left);
    int rightHeight = updateHeights(n->right);
    n->height = 1 + maxOf(leftHeight, rightHeight);
    return n->height;
}

int balanceFactor(treeNode* n) {
    if (n == NULL) return 0;
    return getHeight(n->left) - getHeight(n->right);
}

int countNodes(treeNode* n) {
    if (n == NULL) return 0;
    return 1 + countNodes(n->left) + countNodes(n->right);
}

int countLeaves(treeNode* n) {
    if (n == NULL) return 0;
    if (n->left == NULL && n->right == NULL) return 1;
    return countLeaves(n->left) + countLeaves(n->right);
}

bool isBalanced(treeNode* n) {
    if (n == NULL) return true;
    int bf = balanceFactor(n);
    if (bf > 1 || bf < -1) return false;
    return isBalanced(n->left) && isBalanced(n->right);
}

void deleteWholeTree(treeNode* n) {
    if (n == NULL) return;
    deleteWholeTree(n->left);
    deleteWholeTree(n->right);
    delete n;
}

treeNode* findNode(int value) {
    treeNode* temp = root;
    while (temp != NULL) {
        if (value == temp->value) return temp;
        if (value < temp->value) temp = temp->left;
        else temp = temp->right;
    }
    return NULL;
}

treeNode* findParent(treeNode* child) {
    treeNode* temp = root;
    while (temp != NULL) {
        if (temp->left == child || temp->right == child) return temp;
        if (child->value < temp->value) temp = temp->left;
        else temp = temp->right;
    }
    return NULL;
}

void replaceChild(treeNode* parent, treeNode* oldChild, treeNode* newChild) {
    if (parent == NULL) root = newChild;
    else if (parent->left == oldChild) parent->left = newChild;
    else parent->right = newChild;
}

// ================= SENDING THE TREE TO THE BROWSER =================
string treeToText(treeNode* n) {
    if (n == NULL) return "null";
    return "{\"id\":" + str(n->value) + ",\"v\":" + str(n->value) +
           ",\"l\":" + treeToText(n->left) + ",\"r\":" + treeToText(n->right) + "}";
}

void showStep(string message, string type = "") {
    updateHeights(root);
    addStep(message, type);
}

void showTree(string message, string type = "") {
    updateHeights(root);
    addStep(message, type, ",\"tree\":" + treeToText(root));
}

void inorderToText(treeNode* n, string& text) {
    if (n == NULL) return;
    inorderToText(n->left, text);
    if (text != "") text += ", ";
    text += str(n->value);
    inorderToText(n->right, text);
}

string inorderText() {
    string text = "";
    inorderToText(root, text);
    if (text == "") return "(empty tree)";
    return "Inorder: " + text;
}

// ================= ROTATIONS =================
treeNode* rotateRight(treeNode* y) {
    treeNode* x = y->left;
    y->left = x->right;
    x->right = y;
    return x;
}

treeNode* rotateLeft(treeNode* x) {
    treeNode* y = x->right;
    x->right = y->left;
    y->left = x;
    return y;
}

treeNode* findUnbalanced(treeNode* n) {
    if (n == NULL) return NULL;
    treeNode* found = findUnbalanced(n->left);
    if (found != NULL) return found;
    found = findUnbalanced(n->right);
    if (found != NULL) return found;
    int bf = balanceFactor(n);
    if (bf > 1 || bf < -1) return n;
    return NULL;
}

void balanceTree(bool animate) {
    if (avlMode == false) return;

    while (true) {
        updateHeights(root);
        treeNode* z = findUnbalanced(root);
        if (z == NULL) break;

        treeNode* parent = findParent(z);
        int bf = balanceFactor(z);
        if (animate) {
            clearColors();
            color(z->value, "del");
            showStep("Node " + str(z->value) + " is unbalanced (balance factor = " + str(bf) + ")", "warn");
        }

        string message;
        if (bf > 1) {
            if (balanceFactor(z->left) < 0) {
                message = "LR case: first rotate LEFT at " + str(z->left->value);
                z->left = rotateLeft(z->left);
            } else {
                message = "LL case: rotate RIGHT at " + str(z->value);
                replaceChild(parent, z, rotateRight(z));
            }
        } else {
            if (balanceFactor(z->right) > 0) {
                message = "RL case: first rotate RIGHT at " + str(z->right->value);
                z->right = rotateRight(z->right);
            } else {
                message = "RR case: rotate LEFT at " + str(z->value);
                replaceChild(parent, z, rotateLeft(z));
            }
        }
        if (animate) showTree(message, "warn");
    }
    updateHeights(root);
}

// ================= INSERT =================
void insertTree(int value) {
    startSteps();
    showStep("Insert " + str(value), "head");

    if (root == NULL) {
        root = createTreeNode(value);
        color(value, "new");
        output = inorderText();
        showTree("Tree is empty, so " + str(value) + " becomes the ROOT", "ok");
        return;
    }

    treeNode* temp = root;
    treeNode* parent = NULL;
    while (temp != NULL) {
        color(temp->value, "visit");
        if (value == temp->value) {
            color(value, "del");
            showStep(str(value) + " already exists (a BST has no duplicates)", "err");
            return;
        }
        parent = temp;
        if (value < temp->value) {
            showStep(str(value) + " < " + str(temp->value) + " -> go LEFT");
            temp = temp->left;
        } else {
            showStep(str(value) + " > " + str(temp->value) + " -> go RIGHT");
            temp = temp->right;
        }
    }

    treeNode* newNode = createTreeNode(value);
    if (value < parent->value) parent->left = newNode;
    else parent->right = newNode;

    clearColors();
    color(value, "new");
    if (value < parent->value) showTree("Empty spot found: " + str(value) + " becomes the LEFT child of " + str(parent->value), "ok");
    else                       showTree("Empty spot found: " + str(value) + " becomes the RIGHT child of " + str(parent->value), "ok");

    balanceTree(true);

    clearColors();
    color(value, "new");
    output = inorderText();
    if (isBalanced(root)) showTree("Done. The tree is balanced", "ok");
    else                  showTree("Done. The tree is NOT balanced (plain BST)", "ok");
}

// ================= SEARCH =================
void searchTree(int value) {
    startSteps();
    showStep("Search " + str(value), "head");

    treeNode* temp = root;
    while (temp != NULL) {
        color(temp->value, "visit");
        if (value == temp->value) {
            color(value, "found");
            output = str(value) + " found";
            showStep("Found " + str(value) + "!", "ok");
            return;
        }
        if (value < temp->value) {
            showStep(str(value) + " < " + str(temp->value) + " -> go LEFT");
            temp = temp->left;
        } else {
            showStep(str(value) + " > " + str(temp->value) + " -> go RIGHT");
            temp = temp->right;
        }
    }
    output = str(value) + " not found";
    showStep(str(value) + " is not in the tree (reached NULL)", "err");
}

// ================= DELETE  (3 cases) =================
void deleteTree(int value) {
    startSteps();
    showStep("Delete " + str(value), "head");

    treeNode* temp = root;
    treeNode* parent = NULL;
    while (temp != NULL && temp->value != value) {
        color(temp->value, "visit");
        if (value < temp->value) showStep(str(value) + " < " + str(temp->value) + " -> go LEFT");
        else                     showStep(str(value) + " > " + str(temp->value) + " -> go RIGHT");
        parent = temp;
        if (value < temp->value) temp = temp->left;
        else temp = temp->right;
    }
    if (temp == NULL) {
        showStep(str(value) + " not found in the tree", "err");
        return;
    }
    color(value, "del");
    showStep("Found " + str(value));

    if (temp->left == NULL && temp->right == NULL) {
        showStep(str(value) + " is a LEAF, so just remove it");
        replaceChild(parent, temp, NULL);
        delete temp;
    }
    else if (temp->left == NULL || temp->right == NULL) {
        treeNode* child;
        if (temp->left != NULL) child = temp->left;
        else child = temp->right;
        showStep(str(value) + " has ONE child, so connect its parent directly to " + str(child->value));
        replaceChild(parent, temp, child);
        delete temp;
    }
    else {
        showStep(str(value) + " has TWO children: find the inorder successor (smallest value in the right subtree)");
        treeNode* succParent = temp;
        treeNode* succ = temp->right;
        color(succ->value, "visit");
        showStep("Go RIGHT to " + str(succ->value));
        while (succ->left != NULL) {
            succParent = succ;
            succ = succ->left;
            color(succ->value, "visit");
            showStep("Go LEFT to " + str(succ->value));
        }
        int succValue = succ->value;
        showStep("Successor is " + str(succValue) + ": copy it into the node, then delete the old " + str(succValue), "warn");

        if (succParent == temp) succParent->right = succ->right;
        else succParent->left = succ->right;
        delete succ;
        temp->value = succValue;

        clearColors();
        color(succValue, "new");
        showTree(str(succValue) + " moved up into the deleted node's place", "warn");
    }

    clearColors();
    showTree("Node removed");
    balanceTree(true);
    clearColors();
    output = inorderText();
    showTree("Deleted " + str(value), "ok");
}

// ================= TRAVERSALS =================
string traversalName = "";
string visitedText = "";

void visitNode(treeNode* n) {
    color(n->value, "visit");
    if (visitedText != "") visitedText += " -> ";
    visitedText += str(n->value);
    output = traversalName + ": " + visitedText;
    showStep("Visit " + str(n->value));
    color(n->value, "done");
}

void inorder(treeNode* n) {
    if (n == NULL) return;
    inorder(n->left);
    visitNode(n);
    inorder(n->right);
}

void preorder(treeNode* n) {
    if (n == NULL) return;
    visitNode(n);
    preorder(n->left);
    preorder(n->right);
}

void postorder(treeNode* n) {
    if (n == NULL) return;
    postorder(n->left);
    postorder(n->right);
    visitNode(n);
}

void levelOrder() {
    if (root == NULL) return;
    treeNode* nodeQueue[100];
    int first = 0, last = 0;
    nodeQueue[last++] = root;
    while (first < last) {
        treeNode* temp = nodeQueue[first++];
        visitNode(temp);
        if (temp->left != NULL)  nodeQueue[last++] = temp->left;
        if (temp->right != NULL) nodeQueue[last++] = temp->right;
    }
}

void traverseTree(string type) {
    startSteps();
    visitedText = "";
    if (type == "preorder")        traversalName = "Preorder";
    else if (type == "postorder")  traversalName = "Postorder";
    else if (type == "levelorder") traversalName = "Level order";
    else                           traversalName = "Inorder";
    showStep(traversalName + " traversal", "head");

    if (root == NULL) { showStep("Tree is empty", "err"); return; }

    if (type == "preorder")        preorder(root);
    else if (type == "postorder")  postorder(root);
    else if (type == "levelorder") levelOrder();
    else                           inorder(root);
    showStep(output, "ok");
}

// ================= HELPERS =================
void insertQuiet(int value) {
    if (root == NULL) { root = createTreeNode(value); return; }
    treeNode* temp = root;
    while (true) {
        if (value == temp->value) return;
        if (value < temp->value) {
            if (temp->left == NULL) { temp->left = createTreeNode(value); break; }
            temp = temp->left;
        } else {
            if (temp->right == NULL) { temp->right = createTreeNode(value); break; }
            temp = temp->right;
        }
    }
    balanceTree(false);
}

void loadSampleTree() {
    startSteps();
    deleteWholeTree(root);
    root = NULL;
    int values[9] = {50, 30, 70, 20, 40, 60, 80, 35, 65};
    for (int i = 0; i < 9; i++) insertQuiet(values[i]);
    output = inorderText();
    showTree("Sample tree loaded", "head");
}

void randomTree() {
    startSteps();
    deleteWholeTree(root);
    root = NULL;
    string used = "";
    int added = 0;
    while (added < 10) {
        int value = 1 + rand() % 99;
        if (findNode(value) == NULL) {
            insertQuiet(value);
            if (used != "") used += ", ";
            used += str(value);
            added++;
        }
    }
    output = inorderText();
    showTree("Random tree built from: " + used, "head");
}

int savedValues[100];
int savedCount = 0;
void saveValues(treeNode* n) {
    if (n == NULL) return;
    savedValues[savedCount++] = n->value;
    saveValues(n->left);
    saveValues(n->right);
}

void setTreeMode(bool useAvl) {
    startSteps();
    avlMode = useAvl;
    savedCount = 0;
    saveValues(root);
    deleteWholeTree(root);
    root = NULL;
    for (int i = 0; i < savedCount; i++) insertQuiet(savedValues[i]);
    if (avlMode) showTree("Switched to AVL mode", "head");
    else         showTree("Switched to plain BST mode", "head");
}

void clearTree() {
    startSteps();
    deleteWholeTree(root);
    root = NULL;
    showTree("Tree cleared", "head");
}

// ================= TREE BASICS =================
int depthOf(int value) {
    int depth = 0;
    treeNode* temp = root;
    while (temp != NULL && temp->value != value) {
        if (value < temp->value) temp = temp->left;
        else temp = temp->right;
        depth++;
    }
    return depth;
}

void listDescendants(treeNode* n, string& list) {
    if (n == NULL) return;
    addItem(list, str(n->value));
    listDescendants(n->left, list);
    listDescendants(n->right, list);
}

void describeAllNodes(treeNode* n, string& list) {
    if (n == NULL) return;
    treeNode* parent = findParent(n);
    int degree = 0;
    if (n->left != NULL) degree++;
    if (n->right != NULL) degree++;
    string parentText = "null";
    if (parent != NULL) parentText = str(parent->value);
    string leafText = "false";
    if (degree == 0) leafText = "true";

    addItem(list, "{\"id\":" + str(n->value) + ",\"v\":" + str(n->value) +
                  ",\"parent\":" + parentText + ",\"depth\":" + str(depthOf(n->value)) +
                  ",\"height\":" + str(n->height - 1) + ",\"degree\":" + str(degree) +
                  ",\"leaf\":" + leafText + "}");
    describeAllNodes(n->left, list);
    describeAllNodes(n->right, list);
}

string nodeInfo(int value) {
    updateHeights(root);
    int total = countNodes(root);
    int leaves = countLeaves(root);
    int edges = 0;
    if (total > 0) edges = total - 1;

    string allNodes = "";
    describeAllNodes(root, allNodes);

    string summary = "{\"size\":" + str(total) + ",\"edges\":" + str(edges) +
                     ",\"height\":" + str(getHeight(root) - 1) + ",\"leaves\":" + str(leaves) +
                     ",\"internal\":" + str(total - leaves) + "}";

    string selected = "null";
    treeNode* n = findNode(value);
    if (n != NULL) {
        treeNode* parent = findParent(n);

        string path = "", ancestors = "";
        treeNode* temp = root;
        while (temp != n) {
            addItem(path, str(temp->value));
            addItem(ancestors, str(temp->value));
            if (value < temp->value) temp = temp->left;
            else temp = temp->right;
        }
        addItem(path, str(n->value));

        string children = "";
        if (n->left != NULL)  addItem(children, str(n->left->value));
        if (n->right != NULL) addItem(children, str(n->right->value));

        string siblings = "";
        if (parent != NULL) {
            if (parent->left == n && parent->right != NULL) addItem(siblings, str(parent->right->value));
            if (parent->right == n && parent->left != NULL) addItem(siblings, str(parent->left->value));
        }

        string descendants = "";
        listDescendants(n->left, descendants);
        listDescendants(n->right, descendants);

        int degree = 0;
        if (n->left != NULL) degree++;
        if (n->right != NULL) degree++;

        string parentText = "null";
        if (parent != NULL) parentText = str(parent->value);
        string isRoot = "false", isLeaf = "false";
        if (parent == NULL) isRoot = "true";
        if (degree == 0) isLeaf = "true";

        selected = "{\"id\":" + str(n->value) + ",\"v\":" + str(n->value) +
                   ",\"parent\":" + parentText + ",\"children\":[" + children + "]" +
                   ",\"siblings\":[" + siblings + "],\"ancestors\":[" + ancestors + "]" +
                   ",\"descendants\":[" + descendants + "],\"path\":[" + path + "]" +
                   ",\"depth\":" + str(depthOf(value)) + ",\"height\":" + str(n->height - 1) +
                   ",\"degree\":" + str(degree) + ",\"subtreeSize\":" + str(countNodes(n)) +
                   ",\"isRoot\":" + isRoot + ",\"isLeaf\":" + isLeaf + "}";
    }

    string rootText = "null";
    if (root != NULL) rootText = str(root->value);
    return "{\"ok\":true,\"tree\":" + treeToText(root) + ",\"rootId\":" + rootText +
           ",\"selected\":" + selected + ",\"nodes\":[" + allNodes + "],\"summary\":" + summary + "}";
}

// ================= REPLY =================
string treeReply() {
    updateHeights(root);
    string balanced = "false";
    if (isBalanced(root)) balanced = "true";
    string mode = "bst";
    if (avlMode) mode = "avl";
    return "{\"ok\":true,\"steps\":[" + steps + "],\"tree\":" + treeToText(root) +
           ",\"mode\":\"" + mode + "\",\"stats\":{\"size\":" + str(countNodes(root)) +
           ",\"height\":" + str(getHeight(root) - 1) + ",\"leaves\":" + str(countLeaves(root)) +
           ",\"balanced\":" + balanced + "}}";
}
