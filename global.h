
void alloc_tree();//prototipo di funzione
FILE * file;
FILE * frame_file;
int hk=0;// indice dell'ultimo elemento attivo di un segmento
int last_added=0;
int s=0;//grandezza di un segmento, sempre dispari
int r=0;//grandezza di un blocco
int f=0;//numero degli elementi del campione
int r_shp=0;// numero di blocchi
int R=0;//grandezza frame memory
int buffer_separator=0;// buffer separator  a<buffer_separator b>buffer_separator
int ** pointer_memory;//memoria di puntatori - ricordiamo che a frame_memory[k] corrisponde pointer_memory[k+1]
int * array;//l'array in input
int * frame_memory;//la frame memory
int g=0;//rappresenta il numero di blocchi attivi
int count=0;//serve per contare il numero di foglie dell'albero binario completo che rappresenta la frame memory
int m=0;//numero di elementi dell'array in input
int t=0;// numero di radici e numero di figli di ogni nodo dell'heap che rappresenta un segmento che deve essere ordinato
typedef struct cbtNode//struttura che rappresenta un nodo dell'albero binario completo
{
    int start;
    int end;

    struct cbtNode  *father;
    struct cbtNode * left;
    struct cbtNode * right;

}cbtNode;
typedef struct complete_binary_tree//struttura che rappresenta l'albero binario completo
{
 cbtNode * root;
 int size;
 cbtNode ** leaves;
}cbt;
cbt* bt;
