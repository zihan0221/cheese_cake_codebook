#define N 200005
int pa[N], ch[N][2], a[N], val[N], st[N];
bool rev_tag[N];
bool nroot(int x){
    return ch[pa[x]][0] == x || ch[pa[x]][1] == x;
}
void pull(int x){
    val[x] = val[lpos] ^ val[rpos] ^ a[x];
}
void rev(int x){
    swap(lpos, rpos);
    rev_tag[x] ^= 1;
}
void push(int x){
    if(rev_tag[x]){
        if(lpos) rev(lpos);
        if(rpos) rev(rpos);
        rev_tag[x] = 0;
    }
}
void rotate(int x){
    int fa = pa[x], gfa = pa[fa], isright = ch[fa][1] == x, c = ch[x][!isright];
    if(nroot(fa)) ch[gfa][ch[gfa][1] == fa] = x;
    ch[x][!isright] = fa;
    ch[fa][isright] = c;
    if(c) pa[c] = fa;
    pa[fa] = x;
    pa[x] = gfa;
    pull(fa);
}
void splay(int x){
    int cur = x, it = 0, fa, gfa;
    st[++it] = cur;
    while(nroot(cur)){
        st[++it] = pa[cur];
        cur = pa[cur];
    }
    while(it) push(st[it--]);
    while(nroot(x)){
        fa = pa[x];
        gfa = pa[fa];
        if(nroot(fa)) rotate((ch[fa][0] == x) ^ (ch[gfa][0] == fa) ? x : fa);
        rotate(x);
    }
    pull(x);
}
void access(int x){
    for(int c = 0; x; x = pa[c = x]){
        splay(x);
        rpos = c;
        pull(x);
    }
}
void makeroot(int x){
    access(x);
    splay(x);
    rev(x);
}
int findroot(int x){
    access(x);
    splay(x);
    while(lpos){
        push(x);
        x = lpos;
    }
    splay(x);
    return x;
}
void split(int x, int y){
    makeroot(x);
    access(y);
    splay(y);
}
void link(int x, int y){
    makeroot(x);
    if(findroot(y) != x) pa[x] = y;
}
void cut(int x, int y){
    makeroot(x);
    if(findroot(y) == x && pa[y] == x && !ch[y][0]){
        pa[y] = rpos = 0;
        pull(x);
    }
}
