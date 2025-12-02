#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_LIVROS 500
#define MAX_USUARIOS 500
#define MAX_EMPRESTIMOS 1000

#define TAM_TITULO 101
#define TAM_AUTOR 81
#define TAM_EDITORA 61
#define TAM_NOME 101
#define TAM_CURSO 51
#define TAM_TEL 16

#define ARQ_LIVROS "livros.txt"
#define ARQ_USUARIOS "usuarios.txt"
#define ARQ_EMPRESTIMOS "emprestimos.txt"

typedef struct {
    int codigo;
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    char editora[TAM_EDITORA];
    int ano;
    int exemplares;
    int exemplares_disponiveis;
    int emprestimos_count;
} Livro;

typedef struct {
    int matricula;
    char nome[TAM_NOME];
    char curso[TAM_CURSO];
    char telefone[TAM_TEL];
    int dia;
    int mes;
    int ano;
} Usuario;

typedef struct {
    int codigo;
    int matricula;
    int livro_codigo;
    int d_emp;
    int m_emp;
    int a_emp;
    int d_ret_prev;
    int m_ret_prev;
    int a_ret_prev;
    int d_dev;
    int m_dev;
    int a_dev;
    int status;   /* 0 = ativo, 1 = devolvido */
    int renovacoes;
} Emprestimo;

/* Vetores globais */
Livro livros[MAX_LIVROS];
int total_livros = 0;

Usuario usuarios[MAX_USUARIOS];
int total_usuarios = 0;

Emprestimo emprestimos[MAX_EMPRESTIMOS];
int total_emprestimos = 0;

/* Protótipos */
void inicializar(void);
void carregar_arquivos(void);
void salvar_arquivos(void);
void backup_automatico(void);
void menu_principal(void);
void pausa(void);
int ler_inteiro(const char *prompt);
void limpar_buffer(void);

void cadastrar_livro(void);
void listar_livros(void);
int procurar_livro_por_codigo(int codigo);
void pesquisar_livro(void);
void salvar_livro_arquivo(FILE *f, Livro *l);
void carregar_livro_arquivo(char *linha);

void cadastrar_usuario(void);
void listar_usuarios(void);
int procurar_usuario_por_matricula(int matricula);
void pesquisar_usuario(void);
void salvar_usuario_arquivo(FILE *f, Usuario *u);
void carregar_usuario_arquivo(char *linha);

void realizar_emprestimo(void);
void listar_emprestimos_ativos(void);
int procurar_emprestimo_por_codigo(int codigo);
void devolver_emprestimo(void);
void salvar_emprestimo_arquivo(FILE *f, Emprestimo *e);
void carregar_emprestimo_arquivo(char *linha);
void relatorios_menu(void);
void relatorio_mais_emprestados(void);
int data_para_numero(int d, int m, int a);
int comparar_datas(int d1, int m1, int a1, int d2, int m2, int a2);
void busca_avancada_livros(void);
void relatorio_usuarios_atrasados(void);
void renovar_emprestimo(void);

void adicionar_dias(int *d, int *m, int *a, int dias);

void salvar_livros_arquivo_individual(void);
void salvar_usuarios_arquivo_individual(void);
void salvar_emprestimos_arquivo_individual(void);

/* busca case-insensitive */
char to_lower(char c);
char* strstr_insensivel(const char* haystack, const char* needle);

/* Implementação */

void limpar_buffer(void) {
    int c;
    c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}


void pausa(void) {
    printf("Pressione ENTER para continuar...");
    getchar();
}

int ler_inteiro(const char *prompt) {
    int x;
    printf("%s", prompt);
    scanf("%d", &x);
    limpar_buffer();
    return x;
}


char to_lower(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}


char* strstr_insensivel(const char* haystack, const char* needle) {
    int i;
    int j;
    int len_h;
    int len_n;

    len_h = (int)strlen(haystack);
    len_n = (int)strlen(needle);

    if (len_n == 0) return (char*)haystack;

    for (i = 0; i <= len_h - len_n; i++) {
        for (j = 0; j < len_n; j++) {
            if (to_lower(haystack[i + j]) != to_lower(needle[j])) {
                break;
            }
        }
        if (j == len_n) {
            return (char*)&haystack[i];
        }
    }
    return NULL;
}

/* backup automático: copia arquivos para .bkp */
void backup_automatico(void) {
    FILE *f1;
    FILE *f2;
    char buffer[512];

    f1 = fopen(ARQ_LIVROS, "r");
    if (f1 != NULL) {
        f2 = fopen("livros.bkp", "w");
        if (f2 != NULL) {
            while (fgets(buffer, sizeof(buffer), f1) != NULL) {
                fputs(buffer, f2);
            }
            fclose(f2);
        }
        fclose(f1);
    }

    f1 = fopen(ARQ_USUARIOS, "r");
    if (f1 != NULL) {
        f2 = fopen("usuarios.bkp", "w");
        if (f2 != NULL) {
            while (fgets(buffer, sizeof(buffer), f1) != NULL) {
                fputs(buffer, f2);
            }
            fclose(f2);
        }
        fclose(f1);
    }

    f1 = fopen(ARQ_EMPRESTIMOS, "r");
    if (f1 != NULL) {
        f2 = fopen("emprestimos.bkp", "w");
        if (f2 != NULL) {
            while (fgets(buffer, sizeof(buffer), f1) != NULL) {
                fputs(buffer, f2);
            }
            fclose(f2);
        }
        fclose(f1);
    }
}

/* carregar arquivos*/
void carregar_arquivos(void) {
    FILE *f;
    char linha[512];

    total_livros = 0;
    f = fopen(ARQ_LIVROS, "r");
    if (f != NULL) {
        while (fgets(linha, sizeof(linha), f) != NULL) {
            carregar_livro_arquivo(linha);
        }
        fclose(f);
    }

    total_usuarios = 0;
    f = fopen(ARQ_USUARIOS, "r");
    if (f != NULL) {
        while (fgets(linha, sizeof(linha), f) != NULL) {
            carregar_usuario_arquivo(linha);
        }
        fclose(f);
    }

    total_emprestimos = 0;
    f = fopen(ARQ_EMPRESTIMOS, "r");
    if (f != NULL) {
        while (fgets(linha, sizeof(linha), f) != NULL) {
            carregar_emprestimo_arquivo(linha);
        }
        fclose(f);
    }
}

/* salvar arquivos */
void salvar_arquivos(void) {
    FILE *f;
    int i;

    f = fopen(ARQ_LIVROS, "w");
    if (f != NULL) {
        for (i = 0; i < total_livros; i++) {
            salvar_livro_arquivo(f, &livros[i]);
        }
        fclose(f);
    }

    f = fopen(ARQ_USUARIOS, "w");
    if (f != NULL) {
        for (i = 0; i < total_usuarios; i++) {
            salvar_usuario_arquivo(f, &usuarios[i]);
        }
        fclose(f);
    }

    f = fopen(ARQ_EMPRESTIMOS, "w");
    if (f != NULL) {
        for (i = 0; i < total_emprestimos; i++) {
            salvar_emprestimo_arquivo(f, &emprestimos[i]);
        }
        fclose(f);
    }
}

/* inicializar */
void inicializar(void) {
    carregar_arquivos();
    backup_automatico();
}

/* Funções de livro */

void cadastrar_livro(void) {
    Livro l;
    int codigo_duplicado;

    printf("\n=== Cadastro de Livro ===\n");
    l.codigo = ler_inteiro("Código (inteiro): ");

    codigo_duplicado = procurar_livro_por_codigo(l.codigo);
    if (codigo_duplicado != -1) {
        printf("Erro: já existe um livro com esse código.\n");
        return;
    }

    printf("Título: ");
    fgets(l.titulo, TAM_TITULO, stdin);
    if (l.titulo[strlen(l.titulo)-1] == '\n') l.titulo[strlen(l.titulo)-1] = '\0';

    printf("Autor: ");
    fgets(l.autor, TAM_AUTOR, stdin);
    if (l.autor[strlen(l.autor)-1] == '\n') l.autor[strlen(l.autor)-1] = '\0';

    printf("Editora: ");
    fgets(l.editora, TAM_EDITORA, stdin);
    if (l.editora[strlen(l.editora)-1] == '\n') l.editora[strlen(l.editora)-1] = '\0';

    l.ano = ler_inteiro("Ano de publicação: ");
    l.exemplares = ler_inteiro("Número de exemplares: ");
    l.exemplares_disponiveis = l.exemplares;
    l.emprestimos_count = 0;

    if (total_livros >= MAX_LIVROS) {
        printf("Capacidade máxima de livros atingida.\n");
        return;
    }
    livros[total_livros] = l;
    total_livros++;
    salvar_arquivos();
    backup_automatico();
    printf("Livro cadastrado com sucesso.\n");
}

void listar_livros(void) {
    int i;
    printf("\n=== Lista de Livros ===\n");
    if (total_livros == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    for (i = 0; i < total_livros; i++) {
        printf("Código: %d | Título: %s | Autor: %s | Editora: %s | Ano: %d | Ex.: %d | Disp.: %d\n",
            livros[i].codigo, livros[i].titulo, livros[i].autor, livros[i].editora,
            livros[i].ano, livros[i].exemplares, livros[i].exemplares_disponiveis);
    }
}

/* procurar livro por código */
int procurar_livro_por_codigo(int codigo) {
    int i;
    for (i = 0; i < total_livros; i++) {
        if (livros[i].codigo == codigo) return i;
    }
    return -1;
}

void pesquisar_livro(void) {
    int opc;
    int cod;
    int i;
    int found;
    char termo[128];

    printf("\nPesquisar livro por:\n1 - Código\n2 - Título\n3 - Autor\nEscolha: ");
    scanf("%d", &opc);
    limpar_buffer();

    if (opc == 1) {
        cod = ler_inteiro("Código: ");
        i = procurar_livro_por_codigo(cod);
        if (i == -1) {
            printf("Livro não encontrado.\n");
        } else {
            Livro *l = &livros[i];
            printf("Código: %d | Título: %s | Autor: %s | Editora: %s | Ano: %d | Disp.: %d\n",
                l->codigo, l->titulo, l->autor, l->editora, l->ano, l->exemplares_disponiveis);
        }
    } else if (opc == 2) {
        printf("Digite termo do título: ");
        fgets(termo, sizeof(termo), stdin);
        if (termo[strlen(termo)-1] == '\n') termo[strlen(termo)-1] = '\0';
        found = 0;
        for (i = 0; i < total_livros; i++) {
            if (strstr_insensivel(livros[i].titulo, termo) != NULL) {
                printf("Código: %d | Título: %s | Autor: %s | Disp.: %d\n",
                    livros[i].codigo, livros[i].titulo, livros[i].autor, livros[i].exemplares_disponiveis);
                found = 1;
            }
        }
        if (!found) printf("Nenhum título encontrado com esse termo.\n");
    } else if (opc == 3) {
        printf("Digite termo do autor: ");
        fgets(termo, sizeof(termo), stdin);
        if (termo[strlen(termo)-1] == '\n') termo[strlen(termo)-1] = '\0';
        found = 0;
        for (i = 0; i < total_livros; i++) {
            if (strstr_insensivel(livros[i].autor, termo) != NULL) {
                printf("Código: %d | Título: %s | Autor: %s | Disp.: %d\n",
                    livros[i].codigo, livros[i].titulo, livros[i].autor, livros[i].exemplares_disponiveis);
                found = 1;
            }
        }
        if (!found) printf("Nenhum autor encontrado com esse termo.\n");
    } else {
        printf("Opção inválida.\n");
    }
}


void carregar_livro_arquivo(char *linha) {
    Livro l;
    char *p;
    char *token;

    p = strchr(linha, '\n');
    if (p) *p = '\0';

    token = strtok(linha, "|");
    if (!token) return; l.codigo = atoi(token);

    token = strtok(NULL, "|"); if (!token) return; strncpy(l.titulo, token, TAM_TITULO); l.titulo[TAM_TITULO-1]='\0';
    token = strtok(NULL, "|"); if (!token) return; strncpy(l.autor, token, TAM_AUTOR); l.autor[TAM_AUTOR-1]='\0';
    token = strtok(NULL, "|"); if (!token) return; strncpy(l.editora, token, TAM_EDITORA); l.editora[TAM_EDITORA-1]='\0';
    token = strtok(NULL, "|"); if (!token) return; l.ano = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; l.exemplares = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; l.exemplares_disponiveis = atoi(token);
    token = strtok(NULL, "|"); if (token) l.emprestimos_count = atoi(token); else l.emprestimos_count = 0;

    if (total_livros < MAX_LIVROS) {
        livros[total_livros++] = l;
    }
}

void salvar_livro_arquivo(FILE *f, Livro *l) {
    fprintf(f, "%d|%s|%s|%s|%d|%d|%d|%d\n",
        l->codigo, l->titulo, l->autor, l->editora,
        l->ano, l->exemplares, l->exemplares_disponiveis, l->emprestimos_count);
}


/* Funções de usuário */

void cadastrar_usuario(void) {
    Usuario u;
    printf("\n=== Cadastro de Usuário ===\n");

    u.matricula = ler_inteiro("Matrícula (inteiro): ");
    if (procurar_usuario_por_matricula(u.matricula) != -1) {
        printf("Erro: matrícula já cadastrada.\n");
        return;
    }

    printf("Nome completo: ");
    fgets(u.nome, TAM_NOME, stdin);
    if (u.nome[strlen(u.nome)-1] == '\n') u.nome[strlen(u.nome)-1] = '\0';

    printf("Curso: ");
    fgets(u.curso, TAM_CURSO, stdin);
    if (u.curso[strlen(u.curso)-1] == '\n') u.curso[strlen(u.curso)-1] = '\0';

    printf("Telefone: ");
    fgets(u.telefone, TAM_TEL, stdin);
    if (u.telefone[strlen(u.telefone)-1] == '\n') u.telefone[strlen(u.telefone)-1] = '\0';

    printf("Data cadastro - Dia: ");
    scanf("%d", &u.dia);
    printf("Mes: ");
    scanf("%d", &u.mes);
    printf("Ano: ");
    scanf("%d", &u.ano);
    limpar_buffer();

    if (total_usuarios >= MAX_USUARIOS) {
        printf("Capacidade máxima de usuários atingida.\n");
        return;
    }
    usuarios[total_usuarios++] = u;
    salvar_arquivos();
    backup_automatico();
    printf("Usuário cadastrado com sucesso.\n");
}

void listar_usuarios(void) {
    int i;
    printf("\n=== Lista de Usuários ===\n");
    if (total_usuarios == 0) {
        printf("Nenhum usuário cadastrado.\n");
        return;
    }
    for (i = 0; i < total_usuarios; i++) {
        printf("Mat.: %d | Nome: %s | Curso: %s | Tel: %s | Cadastro: %02d/%02d/%04d\n",
            usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso, usuarios[i].telefone,
            usuarios[i].dia, usuarios[i].mes, usuarios[i].ano);
    }
}

int procurar_usuario_por_matricula(int matricula) {
    int i;
    for (i = 0; i < total_usuarios; i++) {
        if (usuarios[i].matricula == matricula) return i;
    }
    return -1;
}

void pesquisar_usuario(void) {
    int opc;
    char termo[128];
    int i;
    int found = 0;

    printf("\nPesquisar usuário por:\n1 - Matrícula\n2 - Nome\nEscolha: ");
    scanf("%d", &opc);
    limpar_buffer();

    if (opc == 1) {
        int mat;
        mat = ler_inteiro("Matrícula: ");
        i = procurar_usuario_por_matricula(mat);
        if (i == -1) printf("Usuário não encontrado.\n");
        else {
            Usuario *u = &usuarios[i];
            printf("Mat: %d | Nome: %s | Curso: %s | Tel: %s | Cadastro: %02d/%02d/%04d\n",
                u->matricula, u->nome, u->curso, u->telefone, u->dia, u->mes, u->ano);
        }
    } else if (opc == 2) {
        printf("Digite termo do nome: ");
        fgets(termo, sizeof(termo), stdin);
        if (termo[strlen(termo)-1] == '\n') termo[strlen(termo)-1] = '\0';
        for (i = 0; i < total_usuarios; i++) {
            if (strstr_insensivel(usuarios[i].nome, termo) != NULL) {
                printf("Mat: %d | Nome: %s | Curso: %s | Tel: %s | Cadastro: %02d/%02d/%04d\n",
                    usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso, usuarios[i].telefone,
                    usuarios[i].dia, usuarios[i].mes, usuarios[i].ano);
                found = 1;
            }
        }
        if (!found) printf("Nenhum usuário encontrado com esse termo.\n");
    } else {
        printf("Opção inválida.\n");
    }
}

void carregar_usuario_arquivo(char *linha) {
    Usuario u;
    char *p;
    char *token;

    p = strchr(linha, '\n');
    if (p) *p = '\0';
    token = strtok(linha, "|"); if (!token) return; u.matricula = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; strncpy(u.nome, token, TAM_NOME); u.nome[TAM_NOME-1]='\0';
    token = strtok(NULL, "|"); if (!token) return; strncpy(u.curso, token, TAM_CURSO); u.curso[TAM_CURSO-1]='\0';
    token = strtok(NULL, "|"); if (!token) return; strncpy(u.telefone, token, TAM_TEL); u.telefone[TAM_TEL-1]='\0';
    token = strtok(NULL, "|"); if (!token) return; u.dia = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; u.mes = atoi(token);
    token = strtok(NULL, "|"); if (token) u.ano = atoi(token); else u.ano = 0;

    if (total_usuarios < MAX_USUARIOS) usuarios[total_usuarios++] = u;
}

void salvar_usuario_arquivo(FILE *f, Usuario *u) {
    fprintf(f, "%d|%s|%s|%s|%d|%d|%d\n",
        u->matricula, u->nome, u->curso, u->telefone, u->dia, u->mes, u->ano);
}

/* Funções de empréstimo */

int procurar_emprestimo_por_codigo(int codigo) {
    int i;
    for (i = 0; i < total_emprestimos; i++) {
        if (emprestimos[i].codigo == codigo) return i;
    }
    return -1;
}

/* datas */
int mes_tem_31(int mes) {
    if (mes==1 || mes==3 || mes==5 || mes==7 || mes==8 || mes==10 || mes==12) return 1;
    return 0;
}
int bissexto(int a) {
    if ((a % 400) == 0) return 1;
    if ((a % 100) == 0) return 0;
    if ((a % 4) == 0) return 1;
    return 0;
}
int dias_no_mes(int m, int a) {
    if (m == 2) return bissexto(a) ? 29 : 28;
    if (mes_tem_31(m)) return 31;
    return 30;
}

void adicionar_dias(int *d, int *m, int *a, int dias) {
    int i;
    for (i = 0; i < dias; i++) {
        (*d)++;
        if (*d > dias_no_mes(*m, *a)) {
            *d = 1;
            (*m)++;
            if (*m > 12) {
                *m = 1;
                (*a)++;
            }
        }
    }
}

void realizar_emprestimo(void) {
    Emprestimo e;
    int idx_usuario;
    int idx_livro;

    printf("\n=== Realizar Empréstimo ===\n");
    e.codigo = ler_inteiro("Código do empréstimo (inteiro): ");
    if (procurar_emprestimo_por_codigo(e.codigo) != -1) {
        printf("Erro: código de empréstimo já existe.\n");
        return;
    }
    e.matricula = ler_inteiro("Matrícula do usuário: ");
    idx_usuario = procurar_usuario_por_matricula(e.matricula);
    if (idx_usuario == -1) {
        printf("Usuário não encontrado.\n");
        return;
    }
    e.livro_codigo = ler_inteiro("Código do livro: ");
    idx_livro = procurar_livro_por_codigo(e.livro_codigo);
    if (idx_livro == -1) {
        printf("Livro não encontrado.\n");
        return;
    }
    if (livros[idx_livro].exemplares_disponiveis <= 0) {
        printf("Não há exemplares disponíveis desse livro.\n");
        return;
    }

    printf("Data do empréstimo - Dia: ");
    scanf("%d", &e.d_emp);
    printf("Mes: ");
    scanf("%d", &e.m_emp);
    printf("Ano: ");
    scanf("%d", &e.a_emp);
    limpar_buffer();

    e.d_ret_prev = e.d_emp;
    e.m_ret_prev = e.m_emp;
    e.a_ret_prev = e.a_emp;
    adicionar_dias(&e.d_ret_prev, &e.m_ret_prev, &e.a_ret_prev, 7);

    e.d_dev = 0; e.m_dev = 0; e.a_dev = 0;
    e.status = 0;
    e.renovacoes = 0;

    if (total_emprestimos >= MAX_EMPRESTIMOS) {
        printf("Limite de empréstimos no sistema atingido.\n");
        return;
    }
    emprestimos[total_emprestimos++] = e;

    livros[idx_livro].exemplares_disponiveis--;
    livros[idx_livro].emprestimos_count++;

    salvar_arquivos();
    backup_automatico();
    printf("Empréstimo registrado com sucesso. Devolução prevista: %02d/%02d/%04d\n",
        e.d_ret_prev, e.m_ret_prev, e.a_ret_prev);
}

void listar_emprestimos_ativos(void) {
    int i;
    printf("\n=== Empréstimos Ativos ===\n");
    for (i = 0; i < total_emprestimos; i++) {
        if (emprestimos[i].status == 0) {
            printf("CodEmp: %d | Mat: %d | LivCod: %d | Emp.: %02d/%02d/%04d | Prev.Devol.: %02d/%02d/%04d | Renovações: %d\n",
                emprestimos[i].codigo, emprestimos[i].matricula, emprestimos[i].livro_codigo,
                emprestimos[i].d_emp, emprestimos[i].m_emp, emprestimos[i].a_emp,
                emprestimos[i].d_ret_prev, emprestimos[i].m_ret_prev, emprestimos[i].a_ret_prev,
                emprestimos[i].renovacoes);
        }
    }
}

void devolver_emprestimo(void) {
    int cod;
    int idx;
    int idx_livro;
    int d;
    int m;
    int a;

    printf("\n=== Devolução ===\n");
    cod = ler_inteiro("Código do empréstimo: ");
    idx = procurar_emprestimo_por_codigo(cod);
    if (idx == -1) {
        printf("Empréstimo não encontrado.\n");
        return;
    }
    if (emprestimos[idx].status == 1) {
        printf("Empréstimo já devolvido.\n");
        return;
    }
    printf("Data da devolução - Dia: ");
    scanf("%d", &d);
    printf("Mes: ");
    scanf("%d", &m);
    printf("Ano: ");
    scanf("%d", &a);
    limpar_buffer();

    emprestimos[idx].d_dev = d;
    emprestimos[idx].m_dev = m;
    emprestimos[idx].a_dev = a;
    emprestimos[idx].status = 1;

    idx_livro = procurar_livro_por_codigo(emprestimos[idx].livro_codigo);
    if (idx_livro != -1) {
        livros[idx_livro].exemplares_disponiveis++;
    }
    salvar_arquivos();
    backup_automatico();
    printf("Devolução registrado com sucesso.\n");
}

void renovar_emprestimo(void) {
    int cod;
    int idx;

    printf("\n=== Renovação de Empréstimo ===\n");
    cod = ler_inteiro("Código do empréstimo: ");
    idx = procurar_emprestimo_por_codigo(cod);
    if (idx == -1) {
        printf("Empréstimo não encontrado.\n");
        return;
    }
    if (emprestimos[idx].status == 1) {
        printf("Empréstimo já devolvido.\n");
        return;
    }
    if (emprestimos[idx].renovacoes >= 2) {
        printf("Limite de renovações atingido (2).\n");
        return;
    }
    adicionar_dias(&emprestimos[idx].d_ret_prev, &emprestimos[idx].m_ret_prev, &emprestimos[idx].a_ret_prev, 7);
    emprestimos[idx].renovacoes++;
    salvar_arquivos();
    backup_automatico();
    printf("Renovação efetuada. Nova previsão: %02d/%02d/%04d\n",
        emprestimos[idx].d_ret_prev, emprestimos[idx].m_ret_prev, emprestimos[idx].a_ret_prev);
}

void salvar_emprestimo_arquivo(FILE *f, Emprestimo *e) {
    fprintf(f, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d\n",
        e->codigo, e->matricula, e->livro_codigo,
        e->d_emp, e->m_emp, e->a_emp,
        e->d_ret_prev, e->m_ret_prev, e->a_ret_prev,
        e->d_dev, e->m_dev, e->a_dev,
        e->status, e->renovacoes);
}

void carregar_emprestimo_arquivo(char *linha) {
    Emprestimo e;
    char *p;
    char *token;

    p = strchr(linha, '\n');
    if (p) *p = '\0';
    token = strtok(linha, "|"); if (!token) return; e.codigo = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.matricula = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.livro_codigo = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.d_emp = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.m_emp = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.a_emp = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.d_ret_prev = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.m_ret_prev = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.a_ret_prev = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.d_dev = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.m_dev = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.a_dev = atoi(token);
    token = strtok(NULL, "|"); if (!token) return; e.status = atoi(token);
    token = strtok(NULL, "|"); if (token) e.renovacoes = atoi(token); else e.renovacoes = 0;

    if (total_emprestimos < MAX_EMPRESTIMOS) emprestimos[total_emprestimos++] = e;
}

/* Relatórios e buscas avançadas */

int data_para_numero(int d, int m, int a) {
    return (a * 10000 + m * 100 + d);
}

int comparar_datas(int d1, int m1, int a1, int d2, int m2, int a2) {
    int n1;
    int n2;
    n1 = data_para_numero(d1,m1,a1);
    n2 = data_para_numero(d2,m2,a2);
    if (n1 < n2) return -1;
    if (n1 == n2) return 0;
    return 1;
}

void relatorio_mais_emprestados(void) {
    int i;
    int j;
    int idx[MAX_LIVROS];
    if (total_livros == 0) { printf("Nenhum livro cadastrado.\n"); return; }
    for (i = 0; i < total_livros; i++) idx[i] = i;
    for (i = 0; i < total_livros - 1; i++) {
        for (j = 0; j < total_livros - 1 - i; j++) {
            if (livros[idx[j]].emprestimos_count < livros[idx[j+1]].emprestimos_count) {
                int tmp = idx[j]; idx[j] = idx[j+1]; idx[j+1] = tmp;
            }
        }
    }
    printf("\n=== Livros mais emprestados ===\n");
    for (i = 0; i < total_livros; i++) {
        printf("%dº - Código: %d | Título: %s | Autor: %s | Empréstimos: %d\n",
            i+1, livros[idx[i]].codigo, livros[idx[i]].titulo, livros[idx[i]].autor, livros[idx[i]].emprestimos_count);
    }
}

void relatorio_usuarios_atrasados(void) {
    int d_at;
    int m_at;
    int a_at;
    int i;
    int encontrado = 0;

    printf("\nInforme a data atual para ver atrasos:\nDia: ");
    scanf("%d", &d_at);
    printf("Mes: ");
    scanf("%d", &m_at);
    printf("Ano: ");
    scanf("%d", &a_at);
    limpar_buffer();

    printf("\n=== Usuários com Empréstimos em Atraso (até %02d/%02d/%04d) ===\n", d_at, m_at, a_at);
    for (i = 0; i < total_emprestimos; i++) {
        if (emprestimos[i].status == 0) {
            if (comparar_datas(emprestimos[i].d_ret_prev, emprestimos[i].m_ret_prev, emprestimos[i].a_ret_prev, d_at, m_at, a_at) < 0) {
                int idxu = procurar_usuario_por_matricula(emprestimos[i].matricula);
                if (idxu != -1) {
                    printf("Mat: %d | Nome: %s | CodEmp: %d | LivroCod: %d | Prev.Devol.: %02d/%02d/%04d\n",
                        usuarios[idxu].matricula, usuarios[idxu].nome, emprestimos[i].codigo,
                        emprestimos[i].livro_codigo, emprestimos[i].d_ret_prev, emprestimos[i].m_ret_prev, emprestimos[i].a_ret_prev);
                    encontrado = 1;
                }
            }
        }
    }
    if (!encontrado) printf("Nenhum usuário com empréstimo em atraso na data informada.\n");
}

void busca_avancada_livros(void) {
    char titulo[128];
    char autor[128];
    char editora[128];
    int ano;
    int i;

    printf("\n=== Busca Avançada de Livros ===\n");
    printf("Digite termo de título (ou ENTER para ignorar): ");
    fgets(titulo, sizeof(titulo), stdin);
    if (titulo[strlen(titulo)-1] == '\n') titulo[strlen(titulo)-1] = '\0';

    printf("Digite termo de autor (ou ENTER para ignorar): ");
    fgets(autor, sizeof(autor), stdin);
    if (autor[strlen(autor)-1] == '\n') autor[strlen(autor)-1] = '\0';

    printf("Digite editora (ou ENTER para ignorar): ");
    fgets(editora, sizeof(editora), stdin);
    if (editora[strlen(editora)-1] == '\n') editora[strlen(editora)-1] = '\0';

    printf("Digite ano (0 para ignorar): ");
    scanf("%d", &ano);
    limpar_buffer();

    printf("\nResultados da busca:\n");
    for (i = 0; i < total_livros; i++) {
        int ok = 1;
        if (strlen(titulo) > 0 && strstr_insensivel(livros[i].titulo, titulo) == NULL) ok = 0;
        if (strlen(autor) > 0 && strstr_insensivel(livros[i].autor, autor) == NULL) ok = 0;
        if (strlen(editora) > 0 && strstr_insensivel(livros[i].editora, editora) == NULL) ok = 0;
        if (ano != 0 && livros[i].ano != ano) ok = 0;
        if (ok) {
            printf("Código: %d | Título: %s | Autor: %s | Editora: %s | Ano: %d | Disp.: %d\n",
                livros[i].codigo, livros[i].titulo, livros[i].autor, livros[i].editora, livros[i].ano, livros[i].exemplares_disponiveis);
        }
    }
}

/* Carregar/Salvar em arquivos das entidades */

void salvar_livros_arquivo_individual(void) {
    FILE *f;
    int i;
    f = fopen(ARQ_LIVROS, "w");
    if (f != NULL) {
        for (i = 0; i < total_livros; i++) {
            salvar_livro_arquivo(f, &livros[i]);
        }
        fclose(f);
    }
}
void salvar_usuarios_arquivo_individual(void) {
    FILE *f;
    int i;
    f = fopen(ARQ_USUARIOS, "w");
    if (f != NULL) {
        for (i = 0; i < total_usuarios; i++) {
            salvar_usuario_arquivo(f, &usuarios[i]);
        }
        fclose(f);
    }
}
void salvar_emprestimos_arquivo_individual(void) {
    FILE *f;
    int i;
    f = fopen(ARQ_EMPRESTIMOS, "w");
    if (f != NULL) {
        for (i = 0; i < total_emprestimos; i++) {
            salvar_emprestimo_arquivo(f, &emprestimos[i]);
        }
        fclose(f);
    }
}

/* Menu principal */

void relatorios_menu(void) {
    int op;
    printf("\n=== Relatórios ===\n");
    printf("1 - Livros mais emprestados\n");
    printf("2 - Usuários com empréstimos em atraso\n");
    printf("3 - Busca avançada de livros (múltiplos critérios)\n");
    printf("4 - Voltar\n");
    printf("Escolha: ");
    scanf("%d", &op);
    limpar_buffer();
    if (op == 1) relatorio_mais_emprestados();
    else if (op == 2) relatorio_usuarios_atrasados();
    else if (op == 3) busca_avancada_livros();
    else if (op == 4) return;
    else printf("Opção inválida.\n");
}

void menu_principal(void) {
    int op;
    int sub;
    op = -1;
    while (1) {
        printf("\n=== Sistema de Gerenciamento de Biblioteca ===\n");
        printf("1 - Livros: Cadastrar / Listar / Pesquisar\n");
        printf("2 - Usuários: Cadastrar / Listar / Pesquisar\n");
        printf("3 - Empréstimos: Realizar / Listar ativos / Devolver / Renovar\n");
        printf("4 - Relatórios / Busca avançada\n");
        printf("5 - Salvar agora / Fazer backup\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &op);
        limpar_buffer();

        if (op == 1) {
            printf("\n=== Menu Livros ===\n1-Cadastrar 2-Listar 3-Pesquisar 4-Voltar\nEscolha: ");
            scanf("%d", &sub);
            limpar_buffer();
            if (sub == 1) cadastrar_livro();
            else if (sub == 2) listar_livros();
            else if (sub == 3) pesquisar_livro();
        } else if (op == 2) {
            printf("\n=== Menu Usuários ===\n1-Cadastrar 2-Listar 3-Pesquisar 4-Voltar\nEscolha: ");
            scanf("%d", &sub);
            limpar_buffer();
            if (sub == 1) cadastrar_usuario();
            else if (sub == 2) listar_usuarios();
            else if (sub == 3) pesquisar_usuario();
        } else if (op == 3) {
            printf("\n=== Menu Empréstimos ===\n1-Realizar 2-Listar ativos 3-Devolver 4-Renovar 5-Voltar\nEscolha: ");
            scanf("%d", &sub);
            limpar_buffer();
            if (sub == 1) realizar_emprestimo();
            else if (sub == 2) listar_emprestimos_ativos();
            else if (sub == 3) devolver_emprestimo();
            else if (sub == 4) renovar_emprestimo();
        } else if (op == 4) {
            relatorios_menu();
        } else if (op == 5) {
            salvar_arquivos();
            backup_automatico();
            printf("Dados salvos e backup gerado.\n");
        } else if (op == 0) {
            salvar_arquivos();
            printf("Saindo... dados salvos.\n");
            break;
        } else {
            printf("Opção inválida.\n");
        }
    }
}

/* Entrypoint */

int main(void) {
    inicializar();
    setlocale (LC_ALL, "portuguese");
    menu_principal();
    return 0;
}
