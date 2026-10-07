#include "node.h"
#include "../error/error.h"

#include <iomanip>
#include <iostream>
#include <sstream>

/** Creates a node with one child.
 *
 * @param kind The AST node kind.
 * @param child The child node to add; null is ignored.
 * @param line The source line where the node occurs.
 */
Node::Node(const std::string& kind, Node* child, int line)
{
    this->kind = kind;
    this->valueType = ValueType::None;

    this->addChild(child);

    this->line = line;
    this->semanticType = "";

    // Initialize unused fields to default values.
    this->stringValue = "";
    this->intValue = 0;
    this->doubleValue = 0.0;
    this->charValue = '\0';
    this->boolValue = false;
}

/**
Use this overload for structural nodes that have no payload and no initial child,
 such as `BreakStatement`, `ContinueStatement`, or an empty list/wrapper node.

    This overload is used for nodes such as empty lists and statements that carry 
 neither a value nor an initial child. 
 */
Node::Node(const std::string& kind, int line){
    this->kind = kind;
    this->valueType = ValueType::None;

    this->line = line;
    this->semanticType = "";

    // Initialize unused fields to default values.
    this->stringValue = "";
    this->intValue = 0;
    this->doubleValue = 0.0;
    this->charValue = '\0';
    this->boolValue = false;
}
/**
Use this overload when a node stores textual information but does not receive 
a child during construction. Examples include identifiers, type names, 
function or variable names, and operator nodes whose operands will be 
appended afterward.

This is the only textual-payload constructor. Fixed text in
 parser actions must therefore be passed explicitly
  as `std::string`, while lexer-owned text must be copied or decoded before 
  its token buffer is freed.
 */
Node::Node(const std::string& kind, const std::string& value, int line){
    this->kind = kind;
    this->valueType = ValueType::String;

    this->line = line;
    this->semanticType = "";

    this->stringValue = value;
    this->intValue = 0;
    this->doubleValue = 0.0;
    this->charValue = '\0';
    this->boolValue = false;
}

/**
Use this overload for nodes whose payload is an integer, 
primarily `IntLiteral` nodes and integer array-size values.

A value of zero is still an active integer payload. */
Node::Node(const std::string& kind, int value, int line){
    this->kind = kind;
    this->valueType = ValueType::Int;

    this->line = line;
    this->semanticType = "";

    this->stringValue = "";
    this->intValue = value;
    this->doubleValue = 0.0;
    this->charValue = '\0';
    this->boolValue = false;
}

/**
Use this overload for nodes whose payload is a floating-point value, 
primarily `DecimalLiteral` nodes.

A value of `0.0` is still an active double payload.
 */
Node::Node(const std::string& kind, double value, int line){
    this->kind = kind;
    this->valueType = ValueType::Double;

    this->line = line;
    this->semanticType = "";

    this->stringValue = "";
    this->intValue = 0;
    this->doubleValue = value;
    this->charValue = '\0';
    this->boolValue = false;
}

/**
Use this overload for `CharacterLiteral` nodes after the parser 
has removed quotes and decoded any escape sequence.

The null character is permitted as an active character payload.
*/
Node::Node(const std::string& kind, char value, int line){
    this->kind = kind;
    this->valueType = ValueType::Char;

    this->line = line;
    this->semanticType = "";

    this->stringValue = "";
    this->intValue = 0;
    this->doubleValue = 0.0;
    this->charValue = value;
    this->boolValue = false;
}

/**
Use this overload for `BooleanLiteral` nodes representing 
the SLangCC values `true` and `false`.

 `False` is an active boolean payload and must not be treated as no value.
 */
Node::Node(const std::string& kind, bool value, int line){
    this->kind = kind;
    this->valueType = ValueType::Bool;

    this->line = line;
    this->semanticType = "";

    this->stringValue = "";
    this->intValue = 0;
    this->doubleValue = 0.0;
    this->charValue = '\0';
    this->boolValue = value;
}

/**
Use this overload when a node needs both a textual 
payload and one initial child. In this parser, prefix 
and postfix increment/decrement nodes use it to store 
the operator while owning the target expression.
 */
Node::Node(const std::string& kind, const std::string& value, Node* child, int line){
    this->kind = kind;
    this->valueType = ValueType::String;

    this->line = line;
    this->semanticType = "";

    this->addChild(child);

    this->stringValue = value;
    this->intValue = 0;
    this->doubleValue = 0.0;
    this->charValue = '\0';
    this->boolValue = false;

}

/**
Use this overload for a structural node that begins with 
two ordered children, such as an assignment target and value,
 an array base and index, or a condition and body.
 */
Node::Node(const std::string& kind, Node* left, Node* right, int line){

    this->kind = kind;
    this->valueType = ValueType::None;

    this->line = line;
    this->semanticType = "";

    this->addChild(left);
    this->addChild(right);

    this->stringValue = "";
    this->intValue = 0;
    this->doubleValue = 0.0;
    this->charValue = '\0';
    this->boolValue = false;
}

/**
Use this overload for a structural node that naturally begins with 
three ordered children. It avoids constructing an empty node and 
then calling `addChild` three times.
 */
Node::Node(const std::string& kind, Node* a, Node* b, Node* c, int line){
    this->kind = kind;
    this->valueType = ValueType::None;

    this->line = line;
    this->semanticType = "";

    this->addChild(a);
    this->addChild(b);
    this->addChild(c);

    this->stringValue = "";
    this->intValue = 0;
    this->doubleValue = 0.0;
    this->charValue = '\0';
    this->boolValue = false;
}

/**
Use this query when traversal, serialization, or validation needs
 to know whether a node owns at least one child.
 */
bool Node::hasChildren() const{
    if(this->children.size()>0){
        return true;
    }
    return false;
}

/**
Use this method when restructuring an AST requires detaching a child from a 
specific position without destroying that child inside the method.

This leaves the Node alive. Usage needs to assume that you can free the node and all child node memory at a later time.
 */
void Node::removeChild(size_t index){
    if(index>0 && index<this->children.size()){
        this->children.erase(this->children.begin() + index);
    }
    else{
        std::cout << "Index invalid: " << index << std::endl;
    }
}

/**
Use this method when an AST transformation must substitute one 
child while preserving its position and recovering the displaced subtree.
 */
Node* Node::replaceChild(size_t index, Node* child){
    if (child == nullptr) {
        std::cout << "Null Child" << std::endl;
        return nullptr;
    }

    if(index > 0 && index < this->children.size()){
        Node* myNode = this->children[index];
        this->children[index] = child;
        return myNode;
    }
    else{
        std::cout << "Index invalid: " << index << std::endl;
        return nullptr;
    }
}

/**
Use this setter during the later semantic-analysis phase to record
 the inferred or declared SLangCC type of a node.

 An empty string restores the unassigned semantic-type state reported
  by the supplied `hasSemanticType`.

*/
void Node::setSemanticType(const std::string& type){
    this->semanticType = type;
}

/**
Use this setter when a compiler transformation or controlled 
test needs to reclassify an existing AST node without rebuilding it.
 */
void Node::setKind(const std::string& kind){
    this->kind = kind;
}


/** Deletes all descendant nodes owned by this node. */
Node::~Node() {
    for (Node* child : children) {
        delete child;
    }
}

/** Adds a child unless the pointer is null.
 *
 * @param child The child node whose ownership is transferred to this node.
 * @return This node, for call chaining.
 */
Node* Node::addChild(Node* child) {
    if (child != nullptr) {
        children.push_back(child);
    }
    return this;
}

/** Checks whether this node has an active typed value.
 *
 * @return True if the node has a value, false otherwise.
 */
bool Node::hasValue() const {
    return valueType != ValueType::None;
}

/** Checks whether semantic analysis has assigned this node a type.
 *
 * @return True if the node has a semantic type, false otherwise.
 */
bool Node::hasSemanticType() const {
    return !semanticType.empty();
}

/** Converts the active payload value to a readable string.
 *
 * @return The formatted value, or an empty string if the node has no value.
 */
std::string Node::valueAsString() const {
    std::ostringstream out;

    switch (valueType) {
        case ValueType::String:
            return stringValue;
        case ValueType::Int:
            return std::to_string(intValue);
        case ValueType::Double:
            out << std::setprecision(15) << doubleValue;
            return out.str();
        case ValueType::Char:
            return std::string(1, charValue);
        case ValueType::Bool:
            return boolValue ? "true" : "false";
        case ValueType::None:
            return "";
    }

    return "";
}

/** Gets a readable name for the active payload value type.
 *
 * This describes the stored payload rather than the node semantic type.
 *
 * @return The payload type name, or an empty string if the node has no value.
 */
std::string Node::typeAsString() const {

    switch (valueType) {
        case ValueType::String:
            return "string";
        case ValueType::Int:
            return "integer";
        case ValueType::Double:
            return "double";
        case ValueType::Char:
            return "character";
        case ValueType::Bool:
            return "boolean";
        case ValueType::None:
            return "";
    }

    return "";
}

/** Prints all local node fields and immediate children for debugging.
 *
 * @return void.
 */
void Node::printNode() {
    std::cout << "kind: " << this->kind << std::endl;
    std::cout << "type: " << typeAsString() << std::endl;
    std::cout << "semantic type: " << semanticType << std::endl;
    std::cout << "string value: " << this->stringValue << std::endl;
    std::cout << "integer value: " << this->intValue << std::endl;
    std::cout << "double value: " << this->doubleValue << std::endl;
    std::cout << "character value: " << std::string(1, this->charValue) << std::endl;
    std::cout << "boolean value: " << this->boolValue << std::endl;

    std::cout << "children:" << std::endl;
    for (std::size_t i = 0; i < children.size(); ++i) {
        std::cout << "  child " << i << std::endl;
        std::cout << "      kind: " << children[i]->kind << std::endl;
        std::cout << "      string value: " << children[i]->stringValue << std::endl;
        std::cout << "      integer value: " << children[i]->intValue << std::endl;
        std::cout << "      double value: " << children[i]->doubleValue << std::endl;
        std::cout << "      character value: " << std::string(1, children[i]->charValue) << std::endl;
        std::cout << "      boolean value: " << children[i]->boolValue << std::endl;
    }
}

/** Builds indentation for formatted JSON output.
 *
 * @param level The non-negative indentation level.
 * @return A string containing two spaces per indentation level.
 */
std::string Node::indent(int level) const {
    return std::string(level * 2, ' ');
}

/** Escapes characters that have special meaning in JSON strings.
 *
 * @param text The unescaped text.
 * @return The JSON-safe escaped text without surrounding quotation marks.
 */
std::string Node::escapeJSON(const std::string& text) {
    std::ostringstream out;

    for (char c : text) {
        switch (c) {
            case '"': out << "\\\""; break;
            case '\\': out << "\\\\"; break;
            case '\n': out << "\\n"; break;
            case '\t': out << "\\t"; break;
            case '\r': out << "\\r"; break;
            case '\b': out << "\\b"; break;
            case '\f': out << "\\f"; break;
            case '\0': out << "\\u0000"; break;
            default: out << c; break;
        }
    }

    return out.str();
}

/** Writes the active value as a JSON value without a field name.
 *
 * @param out The output stream to write to.
 * @return void.
 */
void Node::writeJSONValue(std::ostream& out) const {
    switch (valueType) {
        case ValueType::String:
            out << "\"" << escapeJSON(stringValue) << "\"";
            break;
        case ValueType::Int:
            out << intValue;
            break;
        case ValueType::Double:
            out << std::setprecision(15) << doubleValue;
            break;
        case ValueType::Char:
            out << "\"" << escapeJSON(std::string(1, charValue)) << "\"";
            break;
        case ValueType::Bool:
            out << (boolValue ? "true" : "false");
            break;
        case ValueType::None:
            break;
    }
}

/** Serializes this node and all descendants to formatted JSON.
 *
 * @param level The initial indentation level.
 * @return The formatted JSON representation of this node hierarchy.
 */
std::string Node::toJSON(int level) const {
    std::ostringstream out;

    out << indent(level) << "{\n";
    out << indent(level + 1) << "\"kind\": \"" << escapeJSON(kind) << "\"" << ",\n";
    if (kind == "Program") {
        out << indent(level + 1) << "\"sourceFile\": \"" << escapeJSON(Error::getSourceFile()) << "\"";
    }
    else {
        out << indent(level + 1) << "\"sourceLine\": \"" << line << "\"";
    }

    if (hasValue()) {
        out << ",\n";
        if (
            kind == "Declarator" ||
            kind == "ArrayDeclarator" ||
            kind == "FunctionDeclaration" ||
            kind == "Identifier" ||
            kind == "Parameter"
        ) {
            out << indent(level + 1) << "\"name\": ";
        }
        else {
            out << indent(level + 1) << "\"value\": ";
        }
        writeJSONValue(out);
    }

    if (hasSemanticType()) {
        out << ",\n";
        out << indent(level + 1) << "\"type\": \"" << escapeJSON(semanticType) << "\"";
    }

    if (!children.empty()) {
        out << ",\n";
        out << indent(level + 1) << "\"children\": [\n";

        for (std::size_t i = 0; i < children.size(); ++i) {
            out << children[i]->toJSON(level + 2);
            if (i + 1 < children.size()) {
                out << ",";
            }
            out << "\n";
        }

        out << indent(level + 1) << "]";
    }

    out << "\n" << indent(level) << "}";
    return out.str();
}

/** Prints this node as JSON to standard output.
 *
 * @return void.
 */
void Node::printJSON() const {
    printJSON(std::cout, 0);
}

/** Prints this node as JSON to a caller-provided stream.
 *
 * @param out The output stream to write to.
 * @param level The initial indentation level.
 * @return void.
 */
void Node::printJSON(std::ostream& out, int level) const {
    out << toJSON(level) << std::endl;
}