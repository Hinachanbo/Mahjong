#ifdef INCLUDED_MAIN

//選手のデータ
struct Score{
    int rank;
    string name;
    string point;
    string group;
};

vector<Score> scores;
unordered_map<string,string> obas;

//ファイル読み込み
void readScore(){
    ifstream fs("scores.csv");//大会サイトからダウンロードしたスコア表
    string line;
    getline(fs,line);//ヘッダをスキップ
    while(getline(fs,line)){
        stringstream ss(line);
        string ran,name,point;
        getline(ss,ran,',');
        getline(ss,name,',');
        getline(ss,point,',');
        scores.push_back({stoi(ran),name,point,"無所属"});
    }
    fs.close();
}
//所属読み込み
void readOba(){
    ifstream fm("obas.csv");
    string line;
    getline(fm,line);
    while(getline(fm,line)){
        stringstream ss(line);
        string name,group;
        getline(ss, name, ',');
        getline(ss, group, ',');
        obas[name] = group;
    }
    fm.close();
}
//結合
void Combine(){
    for(auto &s : scores){
        if(obas.count(s.name)) s.group = obas[s.name];
    }
}
//前処理
void Preprocessing(){
    readScore();
    readOba();
    Combine();
}
//乱数生成
class Random_Gen{
    random_device seed_gen;
    mt19937 engine;
    uniform_int_distribution<int64_t> dist;
    public:
        // Constructor [l,r]で生成する値の範囲を指定
        Random_Gen() : engine(seed_gen()) {}
        Random_Gen(int64_t l, int64_t r) : engine(seed_gen()), dist(l,r) {}
        
        // 現在の生成する値の範囲をstd::pairで返す
        pair<int64_t,int64_t> get_range(){
            return make_pair(dist.min(),dist.max());
        }
        // 生成する値の範囲を[l,r]に変更する
        void set_range(int64_t l, int64_t r){
            uniform_int_distribution<int64_t>::param_type Param(l,r);
            dist.param(Param);
        }
        // [l,r]内の一様分布の整数を返す
        int64_t gen(){
            return dist(engine);
        }
        int64_t operator()(){ return gen(); }
};

//ダミーデータの作成
void dummy(int num){
    assert(num >= 18);
    // scores.csv
    ofstream fs("scores_dummy.csv");
    fs << "順位,名前,ポイント\n";
    vector<string> s(num);
    REP(i,num) s[i] = "プレイヤー" + to_string(i+1);
    REP(i,num){
        fs << i+1 << "," << s[i] << "," << 100 - i*3 << "\n";
    }
    fs.close();

    // members.csv
    Random_Gen rg(0,5);
    vector<string> oba = {"包","報","鳳","保","コン","蛇"};
    ofstream fm("obas_dummy.csv");
    fm << "名前,所属\n";
    REP(i,num){
        if(rg.gen() >= 3) continue;
        fm << s[i] << "," << oba[rg.gen()] << "\n";
    }
    fm.close();
}

int main(){
    //dummy(52);
    Preprocessing();
    //おば代表を決める
    unordered_map<string,string> rep; //名前->勝ち上がり
    unordered_map<string,string> Obarep; //所属->代表名
    for(auto &s : scores){
        if(s.group == "無所属") continue;
        if(!Obarep.count(s.group)){
            //上位から読んでいる（はず）ので更新必要なし
            Obarep[s.group] = s.name;
            rep[s.name] = s.group;
            }
        }
    //成績上位を決める
    for(auto &s : scores){
        if(rep.count(s.name)) continue;
        if(rep.size() < 18) rep[s.name] = "無所属";
    }
    //順位表出力
    ofstream fo("result.csv");
    fo << "順位,プレイヤー名,ポイント,所属,勝ち抜け\n";
    for(auto &s : scores){
        string judge = "";
        if(rep.count(s.name)) judge = rep[s.name] + "おば代表";
        if(judge == "無所属おば代表") judge = "成績上位";
        fo << 
        s.rank << "," <<
        s.name << "," <<
        s.point << "," <<
        (s.group != "無所属" ? s.group : "") << "," <<
        judge << "\n";
    }
    fo.close();

    //本戦の組み分けを決める
    using P = pair<string,ll>;
    vector<P> lis;
    Random_Gen rg(0,1000);
    for(auto [name, v] : rep){
        lis.push_back({name,rg.gen()});
    }
    sort(ALL(lis),[](P a, P b){
        return a.second > b.second;
    });
    ofstream fo2("tournament.csv");
    fo2 << "プレイヤー名\n";
    REP(i,6){
        REP(j,3){
            fo2 << lis[3*i+j].first;
            if(rep[lis[3*i+j].first] != "無所属") fo2 << '(' << rep[lis[3*i+j].first] << ')';
            fo2 << "\n";
        }
       fo2 << "\n";
    }
    fo2.close();
}


#else
#define INCLUDED_MAIN

#include <bits/stdc++.h>
using namespace std;
using ll=long long;

//　REP関数
#define OVERLOAD_REP(_1, _2, _3, name, ...) name
#define REP1(i, n) for (auto i = std::decay_t<decltype(n)>{}; (i) != (n); ++(i))
#define REP2(i, l, r) for (auto i = (l); (i) != (r); ++(i))
#define REP(...) OVERLOAD_REP(__VA_ARGS__, REP2, REP1)(__VA_ARGS__)
#define FOR(e, c) for(auto &&e : c)
// ALL関数・SORT関数
#define ALL(...) std::begin(__VA_ARGS__), std::end(__VA_ARGS__)
#define RALL(...) std::rbegin(__VA_ARGS__), std::rend(__VA_ARGS__)
#define SORT(x) sort(ALL(x))
#define RSORT(x) sort(RALL(x))
#include __FILE__
#endif
/*
fpfpfpfpfpfpfpfpfpfpfpfpfpfpWWfWWWWWkkkkkkkkWWWkWfffpfpfpfpfpfpfpfpfpfpfpfpfpfpf
pfpfpfpfpfpfpfpfpfpfpfpWUUQF.kkkkkkkkkkkkkkkkkkkkkkkkWkWWpfpfpfpfpfpfpfpfpfpfpfp
fpfpfpfpfpfpfpfpfpfWUUuzud9(kkkHYY"71+J(((-J+?7TUWkkkkkkkHkXWpfpfpfpfpfpfpfpfpfp
pfpfpfpfpfpfpfpfWVB8uuzQ#<JY=(-gMMHUXuuuuuuuuXWMMQ./7WkkkkkkkkXWpfpfpfpfpfpfpfpf
fpfpfpfpfpfpfpUGOZOOOwX@_i-M8uuuuuuuuuuuuuuuuuuuuuuXMa(4kkkkkbkkkWWpfpfpfpfpfpfp
pfpfpfpfpfpfUz===1gV"<TMM8uuuuuuuuuuuuuuuuuuuuuuuuuuppMp?bkkkkkkkkHWfpfpfpfpfpff
fpfpfpfpfpUI==ugY1(dH=.BuuuuuuuuuuuuuuuuuuuuuuuuuuuXpppM-HkkkkkkkkkkHWpfpfpfpfpp
pfpfpfpfWasV"=(JWkkf(MSuuXkXWWWppfWWWBSkXuuuuuuuXXWpffpMe?UkkbkkkkkkkkkWfpfpfpff
fpfpfpWXggQWkkkkkkf(#uuXUuuuuuXW9Izz<<<<<7YWkfpppfpppWVC;Ta_4kkkkkkkbkkkXWpfpfpp
pfpfpWXkkkkkkkH=+7(#uuuuuuuXX9z<;;;;;;;;;;;;;;?7TYYT>+++c<+?m(4bkkkkkkkkkkWfpffp
fpfpXXkkkkkkkk%J<?MXuuuuuQVC<;;;;j3;;;;;;;;<;;;;;;+zj(:((:2;;T,?kkkkkkkbkkHWppff
pfpXXbkkkkkkkH(b<>?V4uuXV<;<;;;;J;;;;;;;;;;+;;;;;;<?<?C:(:(<;;?p?kkbkkkkkkkHWfpp
fpWXkkkkkkkkkH.bC>+(XXV><~(<<<<d1<;;;;;;;;<<1<~<~~~~~1?1<<;;;;;J2OkkkkkkkbkkHWff
fpXkkkkkbkHYi-V5(H-JT;;<~(>..~(F~~.~.~.~.~~.(,-(1((((j<;;;;;;;;<N,kkkkbkkkkbkkpf
pWbkkkkkkf(W3(T4uszzv;;;<(+<;+tR++-________(dS=+<z;;<v2;;;;;;;;;d.kkkkkkkkkkkkXp
fXkkkbkkkW.?4GJ,:4W$;;;;;jW1;J.b==l+;;;:;;;:j_4=zdx;;z$;;;;;;jz;d.kkkkkkkkkkkbHf
Wkkkkkkkkkkkkm_b:(K<;;;;;y(STP?Ul==lz;;;;C<;J_?UUd4c;lw;;;;;;<S<J;XkkkbkkbkkkkkX
WkkkkkkkkkkkkK,b+M61C1;;V` _4]`(=ll==z+;;;;;+L-_?d /x=w;;;;+;+dzj]JkkkkkkkkkkkkK
Wkkkkbkkbkkbkk.1.#zv<(:j%(dB"YTN,?7777777uMB6mXT9a,`_42;;;+;+lzI<E(kkkkkkkkkkkkH
bkkkkkkkkkkkkbkb_#z-J<(z(f.Xgg..7`````` `= .gggL. ?h_.6;x?z<IukI;W.kkkbkkbkkbkkb
bkkkkkkkkkkkkkkk-N=lz+<<|`,UHHX[``  ` `` ` jXHHu$ `` c;+d<j<kY` 3d-Wbkkkkkkkkkkk
WkkbkkbkkbkkkkkkLJgHz=++1``7XX7  `` `` ````.7XZ7```.J;+1+l=z^` `(?bjkkkkkkkkkkkH
Wkkkkkkkkkkkbkkkk,".4elzJ, ` `` ` ` `` ` ` .` `  `.3+1=lzz3]``.(<;?e?kkbkkbkkkkH
Wbkkkkkkkkkkkkkkkkkk}d7Geda,` ` `` _  ```  ``` `.dus&xZC;;+hJV>;;;;?h(4kkkkkkkkH
fkkkbkkbkkkkkkkkkkkK(@j3u.`` ` ` ``` `` `` ` `` ``  (z;;;;jz==lz<1+;;7a(TWkkkbkW
fWkkkkkkkkbkkbkkkUYidv<<+Z..``._???1` `` `` ` `` `.-Dz;;;<Z=ll=llz<?7i+JTG.+77if
pfkkkkkkkkkkkHY:(dM#C;+lldlv6J!```,i` `` ` `` ..JUkd==;;;jHHAx=zUzv<C?1;;;;;<+dp
fpWbkkbkkkkb=-WHXH5;<+l=uDlud\` `.J&.((JJzZUUrrQXHHSl=;;;dkkXXWkl=O<<<4zllzqd5fp
fpfWkkkkkkkR,NXyyWHAgaxzZ=dbP` `.J;;+1v7!~?7ZqHWWWB=lz++JHHHHyXKlllv<Z+<1lVa(fpf
pfpfWkkkkkkH-NkKWHWkkXyyWWHHH&+-hJJs&s...``` WHHHHWyZyZZyZyZyWk@==lz;+z?x;?1Xpfp
fpfpfWkkkkkk[dqkXyZyyZyWWWWWWXkXZyZyZyyWWA++dyZyZyXWyZyyZyZyykH6=l=z;;1;;4+Xfpff
pfpfppWbkkkkb,NqHZyZyZZyZZyZZyZyyZyZyZZyyZZyZyyZyZZyZyZZyZZyXqH=l=l><;1<;jXfpfpp
fpfpffpWbkkkk-MkqXZyZyyZyyZyyZyZZyZyZyZZyyZyZZyZyZyZyZyZyyZZWk@l=lv+<;z<jpfpfpff
pfpfpfppfWkkbL?NHHQkkyZyyZyZZyZyZyZyZyyZZyZyyZZyZyZyZyZXXQkHMYI=lv<l<<udpfpfpfpp
fpfpfpfpppfHkk[dHqkqkkqHHHHqHWQQQQQkkkkkkkkQQQQQQQWHMMHqqkqk#ll=v<zv+dppfpfpfpff
pfpfpfffpfppfHR,NkqkqqkqqkqqkqqkqkqkqkqqqqkqkqkqqkqkqkqqkqkHI=lv+lzdppfpfpfpfppf
fpfpfppffpffpff,MkkqkqbbbHWWHHHHHHHkkkkkkkkkHHHHHHWWyyZWqkqKl=1+udpfpfpfpfpfpfpp
pfpfpfppfpfpfppfWHkqkqkbbbyyZyZyZyZyZyZyyZyyZyZZyZZyZZXqkqHhgWMWpffpfpfpfpfpfffp
fpfpfpffpfpfpfpfppfpHHqbHz0zuUXyXZyyZyZyZyZyZyyXXXXUzI1WkkMnXfpfpfpfpfpfpfpfppff
pfpfpfpfpfpfpffpffpfpfpppbkAuZJC2WJV0TYTVY6yXzIhJJOnSXWHppffppfpfpfpfpfpfpfpfppf
fpfpfpfpfpfpfppfppfpfpffpfppffWWXykduskXAOkdyyyXXWffpffpfppffpfpfpfpfpfpfpfpffpp
*/