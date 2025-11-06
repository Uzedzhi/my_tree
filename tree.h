#ifndef TREE_H
#define TREE_H

#include <stdio.h>

#include "sassert.h"
#include "error_manage.h"

typedef const char * const string;

error_t error = {};
const int POISON = 0;
static int count_nodes = 0;
const size_t ARR_INIT_SIZE = 10;
const size_t MAX_STR_SIZE = 300;
string dump_site_name = "graph.html";
string dump_graph_txt_file_name = "graph/graph.txt";
string error_text[] = { "your pointer to  func is 0", "dads pointer to son is not the same as sons pointer to dad",
                        "size of tree is invalid", "node visited more than 1 time"};
const size_t command_count = 2;
string command_desc[command_count] = {"Before operation happened", "after insertion happened"};

enum TreeErr {
    ERR_PTR_NULL                            = 0,
    ERR_INVALID_RELATION_WITH_DAD_AND_SON   = 1,
    ERR_INVALID_SIZE                        = 2,
    ERR_INCORRECT_CONNECTIONS               = 3,
    ERR_CMD_INVALID                         = 4
};
enum TreeCmd {
    BEFORE          = 0,
    INSERT          = 1,

};

enum dirType {
    RIGHT_DIRECTION = 0,
    LEFT_DIRECTION  = 1,
    NO_DIRECTION    = 2
};

typedef int TreeElem_t;
typedef struct Node_t {
    TreeElem_t data;
    Node_t* parent;
    Node_t* left;
    Node_t* right;
} Node_t;
typedef struct Tree_t {
    size_t num_of_nodes;
    Node_t* root;
} Tree_t;

#ifndef NDEBUG
#define TreeCtor(tree_name) \
    Tree_t* tree_name = (Tree_t *) calloc(1, sizeof(Tree_t));\
    TreeCtor_internal(tree_name);\
    print_site_header();
#else
#endif

void TreeDtor(Tree_t* tree);
void NodeDtor(Node_t *node);
void print_site_header();
error_t create_tree_graph(Tree_t *tree);
void InsertValue_internal(int value, Tree_t *tree);
error_t NodeVerify(Node_t* node, int *counter, int num_of_elements, bool incorrect_nodes[], Node_t* root_ptr);
void print_nodes_to_dump_file(Node_t * node, FILE *fp, int rank, dirType type_of_direction, bool incorrect_nodes[], int *counter);
void PrintNode(const Node_t* node);
void TreeCtor_internal(Tree_t * tree);
error_t open_live_server();

#endif // TREE_H