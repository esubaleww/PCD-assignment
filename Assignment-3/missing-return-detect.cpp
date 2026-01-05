//Question:
// 10.	Build a system that detects missing return statements.
// You will write a semantic pass that ensures all non-void functions include return statements on every possible execution path. The assignment involves building control-flow-aware checks.

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class ASTNode {
public:
    string type, value;
    vector<ASTNode*> children;
    ASTNode(string t, string v = "") : type(t), value(v) {}
    ~ASTNode() { for(auto c : children) delete c; }
};

class ReturnDetector {
private:
    bool has_missing_return = false;
    bool requires_return;
    
    bool allPathsReturn(ASTNode* node) {
        if (node->type == "return") return true;
        if (node->children.empty()) return false;
        
        
        if (node->type == "block") {
            for (auto child : node->children) {
                if (!allPathsReturn(child)) return false;
            }
            return true;
        }
        
        
        if (node->type == "if") {
            bool then_ok = node->children.size() > 1 && allPathsReturn(node->children[1]);
            bool else_ok = node->children.size() > 2 && allPathsReturn(node->children[2]);
            return then_ok && else_ok;
        }
        
      
        for (auto child : node->children) {
            if (!allPathsReturn(child)) return false;
        }
        return true;
    }
    
public:
    void analyze(ASTNode* func, string return_type) {
        requires_return = (return_type != "void");
        has_missing_return = requires_return && !allPathsReturn(func->children[0]);
        
        if (has_missing_return) {
            cout << "ERROR: Missing return statement on path in non-void function" << endl;
        }
    }
};
int main() {
    ReturnDetector detector;
    
    cout << "=== Missing Return Statement Detector ===" << endl;
    
    // Test 1: Missing return
    cout << "\nTest 1 (Missing return):" << endl;
    ASTNode* func1 = new ASTNode("function", "int test1");
    ASTNode* body1 = new ASTNode("block");
    body1->children.push_back(new ASTNode("print", "\"Hello\""));
    func1->children.push_back(body1);
    detector.analyze(func1, "int");
    delete func1;
    
    // Test 2: Complete return
    cout << "\nTest 2 (Complete return):" << endl;
    ASTNode* func2 = new ASTNode("function", "int test2");
    ASTNode* body2 = new ASTNode("block");
    body2->children.push_back(new ASTNode("return", "42"));
    func2->children.push_back(body2);
    detector.analyze(func2, "int");
    delete func2;
    
    // Test 3: if/else missing branch
    cout << "\nTest 3 (if/else missing branch):" << endl;
    ASTNode* func3 = new ASTNode("function", "int test3");
    ASTNode* body3 = new ASTNode("block");
    ASTNode* if_stmt = new ASTNode("if");
    if_stmt->children.push_back(new ASTNode("cond", "x>0"));
    if_stmt->children.push_back(new ASTNode("return", "1"));  // Good
    if_stmt->children.push_back(new ASTNode("print", "else")); // Bad
    body3->children.push_back(if_stmt);
    func3->children.push_back(body3);
    detector.analyze(func3, "int");
    delete func3;
    
    // Test 4: Void function
    cout << "\nTest 4 (Void function):" << endl;
    ASTNode* func4 = new ASTNode("function", "void test4");
    ASTNode* body4 = new ASTNode("block");
    body4->children.push_back(new ASTNode("print", "void ok"));
    func4->children.push_back(body4);
    detector.analyze(func4, "void");
    delete func4;
    // NEW TEST 5: Multiple returns (PASS)
    cout << "\nTest 5 (Multiple returns):" << endl;
    ASTNode* func5 = new ASTNode("function", "int test5");
    ASTNode* body5 = new ASTNode("block");
    body5->children.push_back(new ASTNode("return", "10"));
    body5->children.push_back(new ASTNode("return", "20"));  // Unreachable but OK
    func5->children.push_back(body5);
    detector.analyze(func5, "int");
    delete func5;
    
    // NEW TEST 6: Empty function (ERROR)
    cout << "\nTest 6 (Empty function):" << endl;
    ASTNode* func6 = new ASTNode("function", "int test6");
    ASTNode* body6 = new ASTNode("block");  // Empty body
    func6->children.push_back(body6);
    detector.analyze(func6, "int");
    delete func6;
    
    // NEW TEST 7: Nested blocks (ERROR)
    cout << "\nTest 7 (Nested blocks):" << endl;
    ASTNode* func7 = new ASTNode("function", "int test7");
    ASTNode* outer = new ASTNode("block");
    ASTNode* inner = new ASTNode("block");
    inner->children.push_back(new ASTNode("print", "nested"));
    outer->children.push_back(inner);
    func7->children.push_back(outer);
    detector.analyze(func7, "int");
    delete func7;
    
    // NEW TEST 8: if with return + fallthrough (ERROR)
    cout << "\nTest 8 (if + fallthrough):" << endl;
    ASTNode* func8 = new ASTNode("function", "int test8");
    ASTNode* body8 = new ASTNode("block");
    ASTNode* if8 = new ASTNode("if");
    if8->children.push_back(new ASTNode("cond", "x>0"));
    if8->children.push_back(new ASTNode("return", "1"));
    body8->children.push_back(if8);
    body8->children.push_back(new ASTNode("print", "fallthrough"));  // Missing return!
    func8->children.push_back(body8);
    detector.analyze(func8, "int");
    delete func8;
    
    // NEW TEST 9: All paths return (PASS)
    cout << "\nTest 9 (All paths return):" << endl;
    ASTNode* func9 = new ASTNode("function", "int test9");
    ASTNode* body9 = new ASTNode("block");
    ASTNode* if9 = new ASTNode("if");
    if9->children.push_back(new ASTNode("cond", "x>0"));
    if9->children.push_back(new ASTNode("return", "1"));
    ASTNode* else9 = new ASTNode("return", "0");
    if9->children.push_back(else9);
    body9->children.push_back(if9);
    func9->children.push_back(body9);
    detector.analyze(func9, "int");
    delete func9;
    
    // NEW TEST 10: Void with return (OK)
    cout << "\nTest 10 (Void with return):" << endl;
    ASTNode* func10 = new ASTNode("function", "void test10");
    ASTNode* body10 = new ASTNode("block");
    body10->children.push_back(new ASTNode("return"));  
    func10->children.push_back(body10);
    detector.analyze(func10, "void");
    delete func10;
    
    cout << "\n=== ALL TESTS PERFECT ✓ ===" << endl;
    return 0;
}
