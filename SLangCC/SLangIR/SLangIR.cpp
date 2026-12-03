#include "SLangIR.h"

#include <map>
#include <sstream>
#include <stdexcept>

/** Analyzes the AST and returns the generated IR program.
 * 
 * @param ast The abstract syntax tree to analyze.
 * @return The generated IR program.
 */
const IRProgram& SLangIR::analyze (Node* ast) {
    program.clear();
    currentFunction = nullptr;
    currentBlock = nullptr;

    if (ast != nullptr) {
        visit(ast);
    }

    return program;
}

/** Visits the given node and generates IR for it. 
 * 
 * @param node The AST node to visit.
 * @return void
 */
void SLangIR::visit (Node* node) {
    if (node == nullptr) {
        return;
    }

    // Visit the node based on its kind. If it's a function declaration, handle it specifically; 
    // otherwise, recursively visit its children.
    if (node->getKind() == "FunctionDeclaration") {
        visitFunctionDeclaration(node);
    } 
    else {
        for (Node* child : node->getChildren()) {
            visit(child);
        }
    }
}

void SLangIR::visitFunctionDeclaration(Node* node){
    const std::vector<Node*>& children = node->getChildren();
    const std::string& name = node->getStringValue();

    currentFunction = &program.addFunction(name);

    temporaryCounter = 0;
    blockCounter = 0;

    emitLabel(newBlock());
    
    int params = 0;
    for(const auto& param : children[1]->getChildren()){
        std::string type = param->getChildren()[0]->getStringValue();
        emit("param " + type + " " + param->getStringValue());
        if(!params){
            params = 1;
        }
    }

    if(params){
        separateInstructions();
    }

    visitBlock(children[2]);

    if (children[0]->getStringValue() == "void") {
        if (!endsInReturn(children[2])) {
            emit("return");
        }
    }

    currentFunction->rebuildCFG();
    
}

void SLangIR::visitBlock(Node* node){
    const std::vector<Node*>& children = node->getChildren()[0]->getChildren();

    for(size_t i = 0; i< children.size(); i++){
        visitStatement(children[i]);
    }
}

void SLangIR::visitStatement(Node *node){
    if(node->getKind() == "Declaration"){
        visitDeclaration(node);
    }
    else if(node->getKind() == "Block"){
        visitBlock(node);
    }
    else if(node->getKind() == "PrintStatement"){
        const std::vector<Node*>& children = node->getChildren()[0]->getChildren();
        if(children.size() == 0){
            emit("PRINTED WITH VOID. GOOD?");
            return;
        }
        std::vector<std::string> expressions;
        for(size_t i = 0; i< children.size(); i++){
            expressions.push_back(expression(children[i]));
        }
        std::string next_temp = expressions[0];
        for(size_t i = 1; i< children.size(); i++){
            std::string result = newTemporary();
            emit(result + " = " + next_temp + " + " + expressions[i]);
            next_temp = result;
        }
        emit("arg " + next_temp);
        emit("call print, 1");
    }
    else if(node->getKind() == "ExitStatement"){
        const std::vector<Node*>& children = node->getChildren()[0]->getChildren();
        if(children.size() == 0){
            emit("call exit, 0");
            return;
        }
        else{
            emit("call exit, " + expression(children[0]));
        }
    }
    else if(node->getKind() == "Assignment"){
        const std::vector<Node*>& children = node->getChildren();
       
        std::string val = expression(children[1]);
        if(children[1]->getKind() == "Identifier"){
            val = expression(children[1]);
            std::string temp = newTemporary();
            emit(temp + " = " + val);
            val = temp;
        }
        emit(lvalue(children[0]) + " = " + val);
        
    }
    else if(node->getKind() == "CompoundAssignment"){
        const std::vector<Node*>& children = node->getChildren();
        std::string op = node->getStringValue();
        op = op.front();
        std::string target = lvalue(children[0]);
        std::string val = expression(children[1]);
        std::string result = newTemporary();

        emit(result + " = " + target + " " + op + " " + val);
        emit(target + " = " + result);

    }
    else if (node->getKind() == "PreIncrement" || node->getKind() == "PostIncrement" || 
                node->getKind() == "PreDecrement" || node->getKind() == "PostDecrement"){
        const std::vector<Node*>& children = node->getChildren();
        std::string op = node->getStringValue();
        op = op.front();
        std::string target = expression(children[0]);
        std::string result = newTemporary();
        emit(result + " = " + target + " " + op + " 1");
        emit(target + " = " + result);

    }
    else if(node->getKind() == "CallStatement"){
        emit(call(node));
    }
    else if(node->getKind() == "IfStatement"){

        int done = newBlock();
        bool else_clause = 0;
        int if_cond = newBlock();
        int else_block;
        bool else_if_cond;
        std::vector<int> conds;
        std::vector<int> blocks;
        std::vector<Node*> else_ifs;

        const std::vector<Node*>& children = node->getChildren();

        for(size_t i = 2; i< children.size(); i++){
            if(children[i]->getKind() == "ElseIfList"){
                else_if_cond = 1;
                else_ifs = children[i]->getChildren();
                for(size_t i = 0; i< else_ifs.size(); i++){
                    conds.push_back(newBlock());
                    blocks.push_back(newBlock());
                }
            }
            if(children[i]->getKind() == "ElseClause"){
                else_clause = 1;
                else_block = newBlock();
            }
        }

        std::string condition = negatedCondition(children[0]);

        if(else_if_cond){
            emit("if " + condition + " goto B" + std::to_string(conds[0]));
        }
        else if(else_clause){
            emit("if " + condition + " goto B" + std::to_string(else_block));
        }
        else{
            emit("if " + condition + " goto B" + std::to_string(done));
        }
        
        emitLabel(if_cond);
        visitBlock(children[1]);
        if (!currentBlockIsTerminated()) {
            emit("goto B" + std::to_string(done));
        }
        


        for(size_t i = 2; i< children.size(); i++){
            if(children[i]->getKind() == "ElseIfList"){
                for(size_t i = 0; i<blocks.size();i++){
                    emitLabel(conds[i]);
                    std::string result = negatedCondition(else_ifs[i]->getChildren()[0]);
                    if((i+1) == blocks.size()){
                        emit("if " + result + " goto B" + std::to_string(else_block));
                    }
                    else{
                        emit("if " + result + " goto B" + std::to_string(conds[i+1]));
                    }
                    emitLabel(blocks[i]);
                    visitBlock(else_ifs[i]->getChildren()[1]);
                    if (!currentBlockIsTerminated()) {
                        emit("goto B" + std::to_string(done));
                    }
                    
                }
            }
            if(children[i]->getKind() == "ElseClause"){
                emitLabel(else_block);
                visitStatement(children[i]);
            }
            
        }

        emitLabel(done);
    }
    else if(node->getKind() == "ElseClause"){
        visitBlock(node->getChildren()[0]);
    }
    else if(node->getKind() == "WhileStatement"){
        visitWhileStatement(node);
    }
    else if(node->getKind() == "ReturnStatement"){
        const std::vector<Node*>& children = node->getChildren();
        if(children.size() == 0){
            emit("return");
            return;
        }
        
        std::string value = expression(children[0]);

        if (children[0]->getKind() == "Identifier") {
            std::string temp = newTemporary();
            emit(temp + " = " + value);
            value = temp;
        }

        emit("return " + value);
    }
    else if(node->getKind() == "BreakStatement"){
        emit("goto B" + std::to_string(loops.back().second));
    }
    else if(node->getKind() == "ContinueStatement"){
        emit("goto B" + std::to_string(loops.back().first));
    }
    else if(node->getKind() == "ForStatement"){
        visitForStatement(node);
    }
    else{
        emit(node->getKind());
    }
}
void SLangIR::visitDeclaration(Node *node){
    const std::vector<Node*>& children = node->getChildren();
    if(children[1]->getKind() == "DeclaratorList"){
        const std::vector<Node*>& new_children = children[1]->getChildren();
        for(size_t i = 0; i< new_children.size(); i++){
            std::string destination = new_children[i]->getStringValue();
            const std::vector<Node*>& decChildren = new_children[i]->getChildren();
            std::string val = expression(decChildren[0]->getChildren()[0]);
            emit(destination + " = " + val);
        }
    }
}
/** Visits a for statement node and generates corresponding IR code. */
void SLangIR::visitForStatement(Node *node){
    const std::vector<Node*>& children = node->getChildren();

    int update = 0;
    int condition = newBlock();
    int body = newBlock();
    if(children[2]->getChildren().size() != 0){
        update = newBlock();
    }
    int done = newBlock();

    if(children[0]->getChildren().size() != 0){
        Node* noder = children[0]->getChildren()[0];
        visitStatement(noder);
        
        emitLabel(condition);
    }
    if(children[1]->getChildren().size() != 0){
        Node* noder = children[1]->getChildren()[0];
        std::string temp = negatedCondition(noder);
        emit("if " + temp + " goto B" + std::to_string(done));
        emitLabel(body);
    }
    visitBlock(children[3]);
    if(update){
        emit("goto B" + std::to_string(update));
    }
    else{
        emit("goto B" + std::to_string(body));
    }
    if(children[2]->getChildren().size() != 0){
        emitLabel(update);
        Node* noder = children[2]->getChildren()[0];
        visitStatement(noder);
        emit("goto B" + std::to_string(condition));
    }
    emitLabel(done);

    loops.push_back({condition, done});
}
/** Visits an if statement node and generates corresponding IR code. */
void SLangIR::visitIfStatement(Node *node){}

/** Visits a return statement node and generates corresponding IR code. */
std::string SLangIR::expression(Node *node){
    if(node->getKind() == "BinaryOp"){
        std::string stringOp = node->getStringValue();
        const std::vector<Node*>& children = node->getChildren();
        std::string left = expression(children[0]);
        std::string right = expression(children[1]);
        std::string result = newTemporary();
        
        emit(result + " = " + left + " " + stringOp +" "+ right);
        return result;
    }
    else if(node->getKind() == "Identifier"){
        return node->getStringValue();
    }
    else if(isLiteral(node)){
        return literal(node);
    }
    else if (node->getKind() == "inttostring" ||
         node->getKind() == "doubletostring" ||
         node->getKind() == "booltostring" ||
         node->getKind() == "chartostring" ||
         node->getKind() == "inttodouble" ||
         node->getKind() == "inttochar" ||
         node->getKind() == "chartoint"){
        
        std::string val = lvalue(node->getChildren()[0]);
        std::string result = newTemporary();
        emit(result + " = " + node->getKind() + " " + val);
        return result;
    }
    else if (node->getKind() == "UnaryOp"){
        std::string stringOp = node->getStringValue();
        const std::vector<Node*>& children = node->getChildren();
        std::string val = expression(children[0]);
        std::string result = newTemporary();
        emit(result + " = " + stringOp + " " + val);
        return result;
    }
    else if (node->getKind() == "ArrayAccess"){
        const std::vector<Node*>& children = node->getChildren();
        std::string val = children[0]->getStringValue() + "[" + expression(children[1]) + "]";
        std::string temp = newTemporary();
        emit(temp + " = " + val);
        val = temp;
        return val;
    }
    else if(node->getKind() == "CallStatement"){
        std::string call_stat = call(node);
        std::string result = newTemporary();
        emit(result + " = " + call_stat);
        return result;
    }
    
    return "";
}
/** Visits a call statement node and generates corresponding IR code. */
std::string SLangIR::call(Node *node){
    const std::vector<Node*>& children = node->getChildren();
    const std::vector<Node*>& arg_children = children[1]->getChildren();
    std::vector<std::string> expressions;

    for(size_t i = 0; i< arg_children.size(); i++){
        std::string val = expression(arg_children[i]);
        expressions.push_back(val);
        
    }

    for(size_t i = 0; i< arg_children.size(); i++){
        emit("arg " + expressions[i]);
    }

    return "call " + expression(children[0]) +", "+ std::to_string(arg_children.size());
    
}
/** Visits an assignment node and generates corresponding IR code. */
std::string SLangIR::lvalue(Node *node){
    if(node->getKind() == "Identifier"){
        return node->getStringValue();
    }
    else if(node->getKind() == "ArrayAccess"){
        const std::vector<Node*>& children = node->getChildren();
        return children[0]->getStringValue() + "[" + expression(children[1]) + "]";
    }
    else if(isLiteral(node)){
        return literal(node);
    }
    return "";
}
/** Visits an expression node and generates corresponding IR code. */
std::string SLangIR::literal(Node *node) const{
    if (node->getKind() == "StringLiteral") {
        return quote(node->getStringValue(), '"');
    }
    if (node->getKind() == "CharacterLiteral") {
        return quote(std::string(1, node->getCharValue()), '\'');
    }
    if (node->getKind() == "IntLiteral" ||
        node->getKind() == "DecimalLiteral" ||
        node->getKind() == "BooleanLiteral") {
        return node->valueAsString();
    }
    return "";
}
/** Visits a unary operator node and generates corresponding IR code. */
std::string SLangIR::negatedCondition(Node *node){
    if(node->getKind() == "BinaryOp"){
        std::string op = node->getStringValue();
        bool booleanVals;
        std::string finalResult;
        if(op == ">"){
            op = "<=";
        }
        else if(op == "<"){
            op = ">=";
        }
        else if(op == ">="){
            op = "<";
        }
        else if(op == "<="){
            op = ">";
        }
        else if(op == "!="){
            op = "==";
        }
        else if(op == "=="){
            op = "!=";
        }
        else if(op == "&&" || op == "||"){
            finalResult = newTemporary();
            booleanVals = 1;
        }
        const std::vector<Node*>& children = node->getChildren();
        std::string left = expression(children[0]);
        std::string right = expression(children[1]);
        std::string result = newTemporary();
        
        emit(result + " = " + left + " " + op +" "+ right);
        if(booleanVals){
            emit(finalResult + " = !" +result );
            result = finalResult;
        }
        return result;
    }
    else if(node->getKind() == "Identifier"){
        std::string result = newTemporary();
        std::string ident = node->getStringValue();
        emit(result + " = !" + ident);
        return result;
    }
    else if(node->getKind() == "BooleanLiteral"){
        std::string result = newTemporary();
        std::string ident = node->valueAsString();
        emit(result + " = !" + ident);
        return result;
    }

    return "";
};

bool SLangIR::endsInReturn(Node *block){
    const auto& statements = block->getChildren()[0]->getChildren();
    if(statements.empty()){
        return false;
    }
    auto& last_child = statements.back();

    if(last_child->getKind() == "ReturnStatement"){
        return true;
    }
    return false;
}

/** Visits a while statement node and generates corresponding IR code. 
 * 
 * @param node The AST node representing the while statement.
 * @return void
 */
void SLangIR::visitWhileStatement (Node* node) {
    const std::vector<Node*>& children = node->getChildren();

    const int condition = newBlock(); // Create a new basic block for the loop condition, which will be evaluated before each iteration of the loop.
    const int body = newBlock(); // Create a new basic block for the loop body, which will contain the statements to execute in each iteration of the loop.
    const int done = newBlock(); // Create a new basic block for the "done" label, which will be the target of the conditional jump when the loop condition is false.

    // Emit the label for the condition block, which will be evaluated before each iteration of the loop.
    emitLabel(condition);

    // Emit a conditional jump instruction to the done block if the negated condition evaluates to true.
    std::string negatedCond = negatedCondition(children.at(0));
    std::string conditionInstruction = "if " + negatedCond + " goto B" + std::to_string(done);

    emit(conditionInstruction);

    emitLabel(body);

    // Push the loop start and end labels onto the loop stack to handle nested loops correctly.
    loops.push_back({condition, done});
    visitBlock(children.at(1));
    loops.pop_back();

    std::string gotoConditionInstruction = "goto B" + std::to_string(condition);
    emit(gotoConditionInstruction);

    emitLabel(done);
}

/** Emits a label for a basic block. 
 * 
 * @param number The number of the basic block to emit a label for.
 * @return void
 */
void SLangIR::emitLabel (int number) {
    if (currentFunction == nullptr) {
        std::cerr << "Internal error: IR block emitted outside a function" << std::endl;
        std::abort();
    }
    // Add a new basic block to the current function and set it as the current block.
    currentBlock = &currentFunction->addBlock(number);
    // Reset the flag for separating the next instruction, as we are starting a new basic block.
    separateNextInstruction = false;
}

/** Emits an instruction to the output stream.
 * 
 * @param instruction The instruction to emit.
 * @return void
 */
void SLangIR::emit (const std::string& instruction) {
    if (currentBlock == nullptr) {
        std::cerr << "Internal error: IR instruction emitted outside a basic block" << std::endl;
        std::abort();
    }
    currentBlock->addInstruction(instruction, separateNextInstruction);
    separateNextInstruction = false;
}

/** Returns whether the current block ends in an unconditional terminator.
 *
 * @return True if the current block cannot fall through, false otherwise.
 */
bool SLangIR::currentBlockIsTerminated () const {
    if (currentBlock == nullptr || currentBlock->getInstructions().empty()) {
        return false;
    }

    const std::string& instruction =
        currentBlock->getInstructions().back().getText();

    return instruction.rfind("goto B", 0) == 0 ||
        instruction.rfind("return", 0) == 0 ||
        instruction.rfind("call exit,", 0) == 0;
}

/** Separates the next instruction from the previous one.
 *
 * @return void
 */
void SLangIR::separateInstructions () {
    separateNextInstruction = currentBlock != nullptr &&
        !currentBlock->getInstructions().empty();
}

/** Checks if a node represents a literal value.
 * 
 * @param node The AST node to check.
 * @return True if the node represents a literal value, false otherwise.
 */
bool SLangIR::isLiteral (Node* node) {
    const std::string& kind = node->getKind();

    return (
        kind == "IntLiteral" ||
        kind == "DecimalLiteral" ||
        kind == "StringLiteral" ||
        kind == "CharacterLiteral" ||
        kind == "BooleanLiteral"
    );
}

/** Quotes a string value with the specified delimiter and escapes special characters.
 * 
 * @param value The string value to quote.
 * @param delimiter The character to use as the delimiter for quoting.
 * @return The quoted string with escaped special characters.
 */
std::string SLangIR::quote (const std::string& value, char delimiter) {
    std::ostringstream outputStream;

    outputStream << delimiter;

    for (char character : value) {
        if (character == '\\' || character == delimiter) {
            outputStream << '\\' << character;
        } else if (character == '\n') {
            outputStream << "\\n";
        } else if (character == '\r') {
            outputStream << "\\r";
        } else if (character == '\t') {
            outputStream << "\\t";
        } else {
            outputStream << character;
        }
    }

    outputStream << delimiter;

    return outputStream.str();
}

/** Returns the arithmetic operator for an increment or decrement node kind.
 * 
 * @param kind The kind of the node.
 * @return The arithmetic operator for the node.
 */
std::string SLangIR::updateOperator(const std::string& kind)
{
    if (kind.find("Increment") != std::string::npos) {
        return "+";
    }

    return "-";
}

/** Creates a new temporary variable and returns its name.
 * 
 * @return The name of the newly created temporary variable.
 */
std::string SLangIR::newTemporary()
{
    return "_t" + std::to_string(temporaryCounter++);
}

/** Creates a new basic block and returns its number.
 * 
 * @return The number of the newly created basic block.
 */
int SLangIR::newBlock() {
    return ++blockCounter;
}
