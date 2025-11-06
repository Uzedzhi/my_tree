#include <stdio.h>

#define ERROR_ADD_DEBUG
#include "sassert.h"
#include "error_manage.h"
#include "tree.h"

int count_graph_files = 0;

void PrintNode(const Node_t* node) {
    printf("(");
    if (node->left != NULL)
        PrintNode(node->left);
    printf("%d", node->data);
    if (node->right != NULL) 
        PrintNode(node->right);
    printf(")");
}

void TreeCtor_internal(Tree_t * tree) {
    sassert(tree, ERR_PTR_NULL);

    tree->root = (Node_t *) calloc(1, sizeof(Node_t));
    sassert(tree->root, ERR_PTR_NULL);
    tree->root->data = POISON;

    tree->num_of_nodes = 0;
}

void print_nodes_to_dump_file(Node_t * node, FILE *fp, int rank, dirType type_of_direction, bool incorrect_nodes[], int *counter) {
    sassert(node,   ERR_PTR_NULL);
    sassert(fp,     ERR_PTR_NULL);


    fprintf(fp, "{\n"
                "rank=%d\n"
                "tree_node_info%p[style=\"rounded\", label=<\n"
                "<TABLE BORDER=\"0\" CELLSPACING=\"0\" CELLBORDER=\"0\" BGCOLOR=\"%s\">\n"
                    "<TR><TD COLSPAN=\"2\"> <FONT POINT-SIZE=\"18\">%d</FONT> </TD></TR>\n"
                    "<TR><TD COLSPAN=\"2\"> <FONT COLOR=\"#64748B\">%p</FONT></TD></TR>\n"
                    "<TR>\n"
                    "<TD PORT=\"left\" ><FONT COLOR=\"#2563eb\">L</FONT> <FONT COLOR=\"#94a3b8\">%p</FONT></TD>\n"
                    "<TD PORT=\"right\"><FONT COLOR=\"#94a3b8\">%p</FONT> <FONT COLOR=\"#db2777\">R</FONT></TD>\n"
                    "</TR>\n"
                "</TABLE>>]\n"
                "}\n", rank, node, (incorrect_nodes[*counter] == true) ? "#d65c5ca9" : "#ffffff", node->data, node, node->left, node->right);
    if (rank != 1)
        fprintf(fp, "tree_node_info%p:%s->tree_node_info%p[minlen=4]\n", node->parent, (type_of_direction == RIGHT_DIRECTION) ? "right" : "left", node);
    (*counter)++;
    if (node->left != NULL) {
        print_nodes_to_dump_file(node->left,  fp, rank + 1, LEFT_DIRECTION, incorrect_nodes, counter);
    }
    if (node->right != NULL) {
        print_nodes_to_dump_file(node->right, fp, rank + 1, RIGHT_DIRECTION, incorrect_nodes, counter);
    }
}

error_t NodeVerify(Node_t* node, int *counter, int num_of_elements, bool incorrect_nodes[], Node_t* root_ptr) {
    if (error.is_error == true)
        return error;

    if (node == NULL) {
        add_error(ERR_PTR_NULL, "node is null");
        incorrect_nodes[*counter] = true;
        return error;
    }
    if (*counter > num_of_elements) {
        add_error(ERR_INVALID_SIZE, "size: %d, max_size: %d", *counter, num_of_elements);
        incorrect_nodes[*counter] = true;
        return error;
    }
    if (!(node->parent == NULL && node == root_ptr) && (node->parent->left != node && node->parent->right != node)) {
        add_error(ERR_INVALID_RELATION_WITH_DAD_AND_SON,"parent: %p\n"
                                                        "left son: %p; right son: %p\n"
                                                        "node address: %p\n", node->parent, node->parent->left, node->parent->right, node);
        incorrect_nodes[*counter] = true;
        return error;
    }

    (*counter)++;
    if (node->left != NULL)
        NodeVerify(node->left,  counter, num_of_elements, incorrect_nodes, root_ptr);
    if (node->right != NULL)
        NodeVerify(node->right, counter, num_of_elements, incorrect_nodes, root_ptr);

    return error;
}

void print_site_header() {
    FILE * fp = fopen(dump_site_name, "w");
    sassert(fp, ERR_PTR_NULL);
    fprintf(fp, "<!DOCTYPE html>\n"
                "<html lang=\"ru\">\n"
                "<head>\n"
                "<style>\n"
                "h2, p{\n"
                "margin: 0;\n"
                "}\n"
                "h2 {\n"
                "color: rgb(30, 0, 255);\n"
                "font-weight: bold;\n"
                "}\n"
                ".images {\n"
                    "position: relative;\n"
                    "display: inline-block;\n"
                    "height: 200px;\n"
                "}\n"
                "</style>\n"
                "<title>my tree dump</title>\n"
                "</head>\n"
                "<body width=\"device-width\">\n"
            );
    fclose(fp);
}

void print_divider(FILE * fp) {
    fprintf(fp, "<h1 style=\"color: #a30f7eff\">||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||</h1>\n");
}

void print_to_html(Tree_t *tree, TreeCmd command, int value) {
    sassert(tree, ERR_PTR_NULL);

    FILE * fp = fopen(dump_site_name, "a");
    sassert(fp, ERR_PTR_NULL);

    if (command == BEFORE) {
        print_divider(fp); // todo in works
    }
    fprintf(fp, "<h2> %s (value: %d)</h2>", command_desc[command], value);
    fprintf(fp,     "<div class=\"images\">\n"
                    "<img src=\"graph/graph%zu.png\" class=\"img1\">\n</div>\n",  count_graph_files);
    count_graph_files++;
    fclose(fp);
}

#ifndef NDEBUG
#define InsertValue(value, tree) \
    create_tree_graph(tree);\
    print_to_html(tree, BEFORE, value);\
\
    InsertValue_internal(value, tree);\
\
    create_tree_graph(tree);\
    print_to_html(tree, INSERT, value);
#else
#define InsertValue(value, tree) \
    InsertValue_internal(value, tree);
#endif

void InsertValue_internal(int value, Tree_t *tree) {
    sassert(tree, ERR_PTR_NULL);

    Node_t* current = tree->root;
    if (current->data == POISON) {
        current->data = value;
    }
    int count = 0;
    while (count++ < tree->num_of_nodes) {
        if (value > current->data) {
            if (current->right != NULL) {
                current = current->right;
            }
            else {
                Node_t* inserted_node = (Node_t *) calloc(1, sizeof(Node_t));
                inserted_node->data = value;
                inserted_node->parent = current;
                current->right = inserted_node;
                break;
            }
        }
        else {
            if (current->left != NULL) {
                current = current->left;
            }
            else {
                Node_t* inserted_node = (Node_t *) calloc(1, sizeof(Node_t));
                inserted_node->data = value;
                inserted_node->parent = current;
                current->left = inserted_node;

                break;

            }
        }
    }
    tree->num_of_nodes++;
}

error_t create_tree_graph(Tree_t *tree) {
    sassert(tree, ERR_PTR_NULL);

    int counter = 0;
    bool incorrect_nodes[tree->num_of_nodes + 1] = {};
    NodeVerify(tree->root, &counter, tree->num_of_nodes, incorrect_nodes, tree->root);
    // for (size_t i = 0; i < tree->num_of_nodes; i++) {
    //     fprintf(stderr, "[%d]", incorrect_nodes[i]);
    // }
    FILE * fp = fopen(dump_graph_txt_file_name, "w");
    sassert(fp, ERR_PTR_NULL);

    fprintf(fp, "digraph {\n"
                "rankdir=TB\n"
                "ranksep=0.0\n"
                "node[shape=box, style=\"rounded,filled\",\n"
                "color=\"#b8caf2ff\",\n"
                "fontname=\"Inter,Helvetica,Arial\",\n"
                "fontcolor=\"#111827\",\n"
                "penwidth=1.2,\n"
                "margin=\"0.06,0.04\"]\n");
    int count = 0;
    print_nodes_to_dump_file(tree->root, fp, 1, NO_DIRECTION, incorrect_nodes, &count);
    fprintf(fp, "}");
    fclose(fp);

    char command[MAX_STR_SIZE] = {};
    snprintf(command, MAX_STR_SIZE - 1, "dot graph/graph.txt -Gdpi=80 -Tpng -o graph/graph%zu.png", count_graph_files);
    if (system(command) != 0) {
        add_error(ERR_CMD_INVALID, "%s", command);
    }
    return error;
}

#ifndef NDEBUG
error_t open_live_server() {
    char command[MAX_STR_SIZE] = {};
    snprintf(command, MAX_STR_SIZE - 1, "open %s", dump_site_name);
    if (system(command) != 0) {
        add_error(ERR_CMD_INVALID, "%s", command);
    }
    return error;
}
#else
error_t open_live_server() {return error;}
#endif 

void NodeDtor(Node_t *node) {
    if (node->left != NULL)
        NodeDtor(node->left);
    if (node->right != NULL)
        NodeDtor(node->right);
    free(node);
}

void print_site_toes() {
    FILE * fp = fopen(dump_site_name, "a");\
    sassert(fp, ERR_PTR_NULL);\

    print_divider(fp);
    fprintf(fp, "</body>\n"
                "</html");
    fclose(fp);
}

void TreeDtor(Tree_t* tree) {
    if (tree != NULL) {
        if (tree->root != NULL) {
            NodeDtor(tree->root);
        free(tree);
        }
    }
    print_site_toes();
}

int main(void) {
    TreeCtor(tree);

    InsertValue(20, tree);
    InsertValue(10, tree);
    InsertValue(7, tree);
    InsertValue(30, tree);
    InsertValue(40, tree);
    InsertValue(50, tree);
    InsertValue(1, tree);
    InsertValue(11, tree);
    InsertValue(29, tree);
    InsertValue(31, tree);
    PrintNode(tree->root);
    create_tree_graph(tree);
    if (error.is_error == 1) {
        print_error(error, error_text);
        TreeDtor(tree);
        return error.recently_added_error_int;
    }

    TreeDtor(tree);
    return 0;
}