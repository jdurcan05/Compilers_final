#include "symbolTable.h"
#include "symbol.h"
#include "../error/error.h"

#include <stdexcept>

/** Prints the entire symbol table to standard output for debugging.
 *
 * @return void.
 */
void SymbolTable::printSymbolTable() const {
    std::cout << std::endl;
    std::cout << "Symbol Table:" << std::endl;
    for (const auto& entry : symbolTable) {
        const std::string& scope = entry.first;
        const std::vector<Symbol*>& symbols = entry.second;

        std::cout << "Scope: " << scope << std::endl;
        for (const Symbol* symbol : symbols) {
            symbol->printSymbol();
        }
    }
}

SymbolTable::SymbolTable(){

}

SymbolTable::~SymbolTable(){
    for (auto& entry : symbolTable) {
        for (Symbol* symbol : entry.second) {
            delete symbol;
        }
    }
}

void SymbolTable::insertSymbol(const std::string& scope, int line, Symbol* symbol){
    if(symbolTable.find(scope) != symbolTable.end()){
        Error::semantic("Function '" + symbol->getName() + "' already exists.", symbol->getLine());
        delete symbol;
        return;
    }
    symbolTable[scope].push_back(symbol);
}

void SymbolTable::insertSymbol(const std::string& scope, Symbol* symbol){
    if(symbolTable.find(scope) == symbolTable.end()){
        Error::semantic("Scope '" + scope + "' does not exists." , symbol->getLine());
        delete symbol;
        return;
    }

    auto myScope = symbolTable[scope];
    for(std::size_t i = 0; i<myScope.size(); i++){
        if(myScope[i]->getName() == symbol->getName()){
            Error::semantic("Symbol '" + symbol->getName() + "' already exists in scope '" + scope + "'.", symbol->getLine());
            delete symbol;
            return;
        }
    }
    symbolTable[scope].push_back(symbol);
}

const Symbol* SymbolTable::lookup(const std::string& scope, const std::string& name, int line) const{
    if(symbolTable.find(scope) == symbolTable.end()){
        return nullptr;
    }
    for (Symbol* symbol : symbolTable.find(scope)->second) {
        if(symbol->getName() == name){
            return symbol;
        }
    }
    return nullptr;
}