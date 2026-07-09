#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
typedef struct s_map{
    int h, w;
    char e, o, f;
    char **m;
}t_map;
static void print_map(t_map *m){
    for(int i = 0; i < m->h; i++)
        fprintf(stdout, "%s\n", m->m[i]);
}
static int min3(int a, int b, int c){
    if(a <= b && a <= c) return a;
    if(b <= a && b <= c) return b;
    return c;
}
static int read_map(FILE *fp , t_map *m){
    int i , j , n;
    char *line = NULL;
    size_t cap = 0;
    m->m = NULL;
    if(fscanf(fp,"%d%c%c%c\n", &m->h,&m->e,&m->o,&m->f) != 4 || m->h <= 0 || m->e == m->o || m->o  == m->f || m->f == m->e)
        return 0;
    m->m = calloc(m->h, sizeof(char *));
    for(i = 0; i < m->h ; i++){
        n = getline(&line,&cap, fp);
        if(n <= 1 || line[n - 1] != '\n') return 0;
        if(!i) m->w = n - 1;
        else if(m->w != n - 1) return 0;
        m->m[i] = malloc(m->w + 1);
        for(j =  0; j < m->w ;j++){
            if(line[j] != m->e && line[j] != m->o)
                return 0;
            m->m[i][j] = line[j];
        }
        m->m[i][j] = 0;
    }
    return m->w > 0;
}
static void solve(t_map *m){
    int *p = calloc(m->w , sizeof(int));
    int *c = calloc(m->w , sizeof(int));
    int x , y , v;
    int bx = 0 , by = 0 , best = 0;
    for(y = 0 ; y < m->h ; y++){
        for(x = 0; x < m->w ; x++){
            v= 0;
            if(m->m[y][x] == m->e)
                v= (x && y) ? min3(p[x],c[x-1],p[x - 1])+1 : 1;
            c[x] = v;
            if(v > best){
                best = v;
                bx = x;
                by = y;
            }
        }
        for(x = 0; x < m->w ; x++)
            p[x] = c[x];
    }
    for(y = by -best + 1;y <=by; y++)
        for(x = bx - best + 1;x<=bx; x++)
            m->m[y][x] = m->f;
}
static void run(FILE *fp){
    t_map m;
    if(!read_map(fp, &m)){
        fprintf(stderr, "map error\n");
        return ;
    }
    solve(&m);
    print_map(&m);
}
int main(int ac, char **av){
    FILE *fp;
    if(ac == 1) run(stdin);
    for(int i = 1; i < ac ; i++){
        fp = fopen(av[i] , "r");
        if(fp){
            run(fp);
            fclose(fp);
        }
        else fprintf(stderr, "map error\n");
        if(i + 1 < ac) fprintf(stdout,"\n");
    }
    return 0;
}