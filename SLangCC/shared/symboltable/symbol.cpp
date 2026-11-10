#include <iostream>
#include <stdexcept>

#include "symbol.h"

/** Prints all symbol fields to standard output for debugging.
 *
 * @return void.
 */
void Symbol::printSymbol() const {
    std::cout << "name: " << this->name << std::endl;
    std::cout << "type: " << this->type << std::endl;

    if (!this->isArray && this->scope != "global") {
        if (this->type == "int") {
            std::cout << "integer value: " << this->intValue << std::endl;
        }
        else if (this->type == "double") {
            std::cout << "double value: " << this->doubleValue << std::endl;
        }
        else if (this->type == "character") {
            std::cout << "character value: " << this->charValue << std::endl;
        }
        else if (this->type == "boolean") {
            std::cout << "boolean value: " << (this->boolValue ? "true" : "false") << std::endl;
        }
        else if (this->type == "string"){
            std::cout << "string value: " << this->stringValue << std::endl;
        }
        else if (this->type == "void") {
            std::cout << "void type" << std::endl;
        }
        else {
            std::cout << "value: <unknown type>" << std::endl;
        }
    }
    else if (this->isArray && this->arraySizeValue > 0) {
        std::cout << "array size: " << this->arraySizeValue << std::endl;
    }
    else if (this->isArray && this->arraySizeSymbol != nullptr) {
        std::cout << "array size symbol: " << this->arraySizeSymbol->getName() << std::endl;
    }

    if (this->isFunction) {
        std::cout << "function parameters: ";
        for (const Symbol* param : this->parameters) {
            std::cout << param->getName() << " (" << param->getType() << "), ";
        }
        std::cout << std::endl;
    }

    std::cout << "source line: " << this->line << std::endl;
    std::cout << "--------------------------" << std::endl;
}

Symbol::Symbol(Node* type, Node* decl){
    const std::string& kind = decl->getKind();
    this->name = decl->getStringValue();
    this->type = type->getStringValue();
    this->line = decl->getLine();

    if(kind == "FunctionDeclaration"){
        this->scope = this->name;
        this->isFunction = true;
        const auto& children = decl->getChildren();
        const auto& params = children[1]->getChildren();

        for(std::size_t i = 0; i<params.size(); i++){
            Node* paramType = params[i]->getChildren()[0];
            this->parameters.push_back(new Symbol(paramType, params[i]));
        }

        this->intValue = 0;
        this->doubleValue = 0.0;
        this->charValue = '\0';
        this->boolValue = false;
        this->stringValue = "";
        this->arraySizeValue = 0;
        this->arraySizeSymbol = nullptr;
        this->arraySizeSymbolName = "";
        this->isArray = false;
    }
    else if(kind == "Parameter"){
        this->intValue = 0;
        this->doubleValue = 0.0;
        this->charValue = '\0';
        this->boolValue = false;
        this->stringValue = "";
        this->arraySizeValue = 0;
        this->arraySizeSymbol = nullptr;
        this->arraySizeSymbolName = "";
        this->isArray = false;
        this->isFunction = false;
        this->scope = "";
    }
    else if(kind == "Declarator"){
        Node* node = decl->getChildren()[0]->getChildren()[0];

        this->intValue = 0;
        this->doubleValue = 0.0;
        this->charValue = '\0';
        this->boolValue = false;
        this->stringValue = "";

        if(node->getKind() == "IntLiteral"){
            this->intValue = node->getIntValue();
        }
        else if(node->getKind() == "DecimalLiteral"){
            this->doubleValue = node->getDoubleValue();
        }
        else if(node->getKind() == "CharacterLiteral"){
            this->charValue = node->getCharValue();
        }
        else if(node->getKind() == "StringLiteral"){
            this->stringValue = node->getStringValue();
        }
        else if(node->getKind() == "BooleanLiteral"){
            this->boolValue = node->getBoolValue();
        }

        this->arraySizeValue = 0;
        this->arraySizeSymbol = nullptr;
        this->arraySizeSymbolName = "";
        this->isArray = false;
        this->isFunction = false;
        this->scope = "";
    }
    else if(kind == "ArrayDeclarator"){
        this->isArray = true;
        Node* node = decl->getChildren()[0];
        if(node->getKind() == "IntLiteral"){
            this->arraySizeValue = node->getIntValue();
            this->arraySizeSymbol = nullptr;
            this->arraySizeSymbolName = "";
        }
        else if(node->getKind() == "Identifier"){
            this->arraySizeSymbol = nullptr;
            this->arraySizeSymbolName = node->getStringValue();
            this->arraySizeValue = 0;
        }
        this->intValue = 0;
        this->doubleValue = 0.0;
        this->charValue = '\0';
        this->boolValue = false;
        this->stringValue = "";
        this->isFunction = false;
        this->scope = "";
    }
}

Symbol::~Symbol(){
    for (std::size_t i = 0; i < this->parameters.size(); i++) {
        delete this->parameters[i];
    }
}

std::string Symbol::getName() const{
    return this->name;
}

std::string Symbol::getType() const{
    return this->type;
}

int Symbol::getIntValue() const{
    return this->intValue;
}

void Symbol::updateScope(const std::string& scope){
    this->scope = scope;
}

void Symbol::updateArraySizeSymbol(const Symbol* symbol){
    this->arraySizeSymbol = symbol;
}

int Symbol::getLine() const{
    return this->line;
}

std::string Symbol::getScope() const{
    return this->scope;
}

std::string Symbol::getArraySizeSymbolName() const{
    return this->arraySizeSymbolName;
}

std::vector<Symbol*> Symbol::getParameters() const{
    return this->parameters;
}

bool Symbol::isArraySymbol() const{
    return this->isArray;
}

int Symbol::getArraySize() const{
    if (this->arraySizeSymbol != nullptr) {
        return this->arraySizeSymbol->getIntValue();
    }
    return this->arraySizeValue;
}