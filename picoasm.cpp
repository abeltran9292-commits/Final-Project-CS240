#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
using Word = uint16_t;

struct Statement { string op; vector<string> args; int line; };

static string trim(string s) {
    size_t a=s.find_first_not_of(" \t\r\n");
    if(a==string::npos) return "";
    size_t b=s.find_last_not_of(" \t\r\n");
    return s.substr(a,b-a+1);
}

static vector<string> tokens(string s) {
    for(char& c:s) if(c==',') c=' ';
    stringstream ss(s); vector<string> out; string x;
    while(ss>>x) out.push_back(x);
    return out;
}

static string upper(string s) { for(char& c:s)c=static_cast<char>(toupper(static_cast<unsigned char>(c))); return s; }

static bool parseNumber(const string& text, int& value) {
    try {
        size_t used=0; int base=10; string s=text;
        bool negative=!s.empty()&&s[0]=='-'; string body=negative?s.substr(1):s;
        if(body.size()>2 && body[0]=='0' && (body[1]=='x'||body[1]=='X')) { base=16; body=body.substr(2); }
        if(body.empty()) return false;
        long long n=stoll(body,&used,base);
        if(used!=body.size()) return false;
        value=negative?-static_cast<int>(n):static_cast<int>(n); return true;
    } catch(...) { return false; }
}

static bool regNumber(const string& text, int& r) {
    string s=upper(text); if(s.size()!=2||s[0]!='R'||s[1]<'0'||s[1]>'7') return false;
    r=s[1]-'0'; return true;
}

static vector<Statement> parseStatements(const string& source, map<string,int>& labels, vector<string>& errors) {
    vector<Statement> result; int pc=0; string line; stringstream input(source); int lineNo=0;
    while(getline(input,line)) {
        ++lineNo; size_t comment=line.find(';'); if(comment!=string::npos) line=line.substr(0,comment); line=trim(line); if(line.empty()) continue;
        size_t colon=line.find(':');
        if(colon!=string::npos) {
            string label=trim(line.substr(0,colon));
            if(label.empty() || labels.count(label)) errors.push_back("line "+to_string(lineNo)+": invalid or duplicate label");
            else labels[label]=pc;
            line=trim(line.substr(colon+1)); if(line.empty()) continue;
        }
        auto t=tokens(line); if(t.empty()) continue;
        Statement st; st.op=upper(t[0]); st.line=lineNo; st.args.assign(t.begin()+1,t.end()); result.push_back(st); ++pc;
    }
    return result;
}

static int resolve(const string& s, const map<string,int>& labels, vector<string>& errors, int line) {
    int n=0; if(parseNumber(s,n)) return n;
    auto it=labels.find(s); if(it!=labels.end()) return it->second;
    errors.push_back("line "+to_string(line)+": undefined label or invalid number '"+s+"'"); return 0;
}

static bool countArgs(const Statement& st, size_t n, vector<string>& errors) {
    if(st.args.size()!=n) { errors.push_back("line "+to_string(st.line)+": "+st.op+" requires "+to_string(n)+" operand(s)"); return false; }
    return true;
}

static Word assembleOne(const Statement& st, const map<string,int>& labels, vector<string>& errors) {
    const string& op=st.op; int rd,rs,rt,n; auto R=[&](const string& s,int& r){if(!regNumber(s,r)){errors.push_back("line "+to_string(st.line)+": invalid register '"+s+"'");return false;}return true;};
    auto R3=[&](){return R(st.args[0],rd)&&R(st.args[1],rs)&&R(st.args[2],rt);};
    map<string,int> codes={{"ADD",0},{"SUB",1},{"AND",2},{"OR",3},{"XOR",4},{"ADDI",5},{"LD",6},{"ST",7},{"JMP",8},{"BEQZ",9},{"BNEZ",10},{"IN",11},{"OUT",12},{"HALT",13},{"NOP",14},{"LI",15}};
    if(!codes.count(op)){errors.push_back("line "+to_string(st.line)+": unknown instruction '"+op+"'");return 0;}
    int c=codes[op];
    if(c<=4){if(!countArgs(st,3,errors)||!R3())return 0;return static_cast<Word>((c<<12)|(rd<<9)|(rs<<6)|(rt<<3));}
    if(op=="ADDI"){if(!countArgs(st,3,errors)||!R(st.args[0],rd)||!R(st.args[1],rs))return 0;n=resolve(st.args[2],labels,errors,st.line);if(n<-32||n>31)errors.push_back("line "+to_string(st.line)+": ADDI immediate must be -32 through 31");return static_cast<Word>((c<<12)|(rd<<9)|(rs<<6)|(n&63));}
    if(op=="LD"||op=="ST"){if(!countArgs(st,2,errors)||!R(st.args[0],rd))return 0;n=resolve(st.args[1],labels,errors,st.line);if(n<0||n>511)errors.push_back("line "+to_string(st.line)+": memory address must be 0 through 511");return static_cast<Word>((c<<12)|(rd<<9)|(n&511));}
    if(op=="JMP"){if(!countArgs(st,1,errors))return 0;n=resolve(st.args[0],labels,errors,st.line);if(n<0||n>4095)errors.push_back("line "+to_string(st.line)+": jump address must be 0 through 4095");return static_cast<Word>((c<<12)|(n&4095));}
    if(op=="BEQZ"||op=="BNEZ"){if(!countArgs(st,2,errors)||!R(st.args[0],rd))return 0;n=resolve(st.args[1],labels,errors,st.line);if(n<0||n>511)errors.push_back("line "+to_string(st.line)+": branch address must be 0 through 511");return static_cast<Word>((c<<12)|(rd<<9)|(n&511));}
    if(op=="IN"||op=="OUT"){if(!countArgs(st,2,errors)||!R(st.args[0],rd))return 0;n=resolve(st.args[1],labels,errors,st.line);if(n<0||n>511)errors.push_back("line "+to_string(st.line)+": port must be 0 through 511");return static_cast<Word>((c<<12)|(rd<<9)|(n&511));}
    if(op=="LI"){if(!countArgs(st,2,errors)||!R(st.args[0],rd))return 0;n=resolve(st.args[1],labels,errors,st.line);if(n<-256||n>255)errors.push_back("line "+to_string(st.line)+": LI immediate must be -256 through 255");return static_cast<Word>((c<<12)|(rd<<9)|(n&511));}
    if(!countArgs(st,0,errors)) return 0;
    return static_cast<Word>(c<<12);
}

static bool assemble(const string& source, vector<Word>& program, vector<string>& errors) {
    map<string,int> labels; auto statements=parseStatements(source,labels,errors);
    for(const auto& st:statements) program.push_back(assembleOne(st,labels,errors));
    return errors.empty();
}

struct Machine {
    int16_t r[8]{}; Word memory[512]{}; int pc=0; bool halted=false; string output; int input=0; int steps=0;
    void out(int port, int value) { if(port==0) output+=to_string(static_cast<int16_t>(value))+"\n"; else if(port==1) output.push_back(static_cast<char>(value)); else if(port==3) output+='\n'; }
    bool run(const vector<Word>& p, string& error) {
        while(!halted) {
            if(++steps>100000){error="execution limit exceeded";return false;}
            if(pc<0||pc>=static_cast<int>(p.size())){error="program counter out of range";return false;}
            Word w=p[pc++]; int op=w>>12, a=(w>>9)&7, b=(w>>6)&7, c=(w>>3)&7;
            auto setFlags=[&](int32_t x){ if(x==0){} };
            switch(op) {
                case 0:r[a]=static_cast<int16_t>(r[b]+r[c]);setFlags(r[a]);break;
                case 1:r[a]=static_cast<int16_t>(r[b]-r[c]);setFlags(r[a]);break;
                case 2:r[a]=r[b]&r[c];break;
                case 3:r[a]=r[b]|r[c];break;
                case 4:r[a]=r[b]^r[c];break;
                case 5:{int imm=w&63;if(imm&32)imm-=64;r[a]=static_cast<int16_t>(r[b]+imm);break;}
                case 6:{int addr=w&511;r[a]=static_cast<int16_t>(memory[addr]);break;}
                case 7:{int addr=w&511;memory[addr]=static_cast<Word>(r[a]);break;}
                case 8:pc=w&4095;break;
                case 9:if(r[a]==0)pc=w&511;break;
                case 10:if(r[a]!=0)pc=w&511;break;
                case 11:if((w&511)==2)cin>>input;r[a]=static_cast<int16_t>(input);break;
                case 12:out(w&511,r[a]);break;
                case 13:halted=true;break;
                case 14:break;
                case 15:{int imm=w&511;if(imm&256)imm-=512;r[a]=static_cast<int16_t>(imm);break;}
                default:error="invalid opcode";return false;
            }
        }
        return true;
    }
};

static bool loadFile(const string& path,string& source){ifstream f(path);if(!f)return false;stringstream s;s<<f.rdbuf();source=s.str();return true;}

static bool runSource(const string& source,const string& expected,bool print=true) {
    vector<Word> p;vector<string> errors;if(!assemble(source,p,errors)){if(print)for(auto&e:errors)cerr<<e<<'\n';return false;}
    Machine m;string runtime;if(!m.run(p,runtime)){cerr<<runtime<<'\n';return false;}
    if(print)cout<<m.output;
    return m.output==expected;
}

static int tests() {
    int passed=0,total=0; auto check=[&](string name,bool ok){++total;cout<<(ok?"PASS ":"FAIL ")<<name<<'\n';if(ok)++passed;};
    check("addition",runSource("LI R1, 7\nLI R2, 5\nADD R3, R1, R2\nOUT R3, 0\nHALT\n","12\n",false));
    check("subtraction",runSource("LI R1, 20\nLI R2, 8\nSUB R3, R1, R2\nOUT R3, 0\nHALT\n","12\n",false));
    check("memory",runSource("LI R1, 42\nST R1, 50\nLD R2, 50\nOUT R2, 0\nHALT\n","42\n",false));
    check("loop",runSource("LI R1, 3\nloop:\nOUT R1, 0\nADDI R1, R1, -1\nBNEZ R1, loop\nHALT\n","3\n2\n1\n",false));
    check("branch zero",runSource("LI R1, 0\nBEQZ R1, zero\nLI R2, 99\nOUT R2, 0\nHALT\nzero:\nLI R2, 1\nOUT R2, 0\nHALT\n","1\n",false));
    check("bitwise OR",runSource("LI R1, 15\nLI R2, 240\nOR R3, R1, R2\nOUT R3, 0\nHALT\n","255\n",false));
    check("character output",runSource("LI R1, 65\nOUT R1, 1\nHALT\n","A",false));
    check("nop",runSource("NOP\nLI R1, 9\nOUT R1, 0\nHALT\n","9\n",false));
    vector<Word> p;vector<string> e;check("invalid register",!assemble("LI R8, 10\n",p,e)&&!e.empty());
    p.clear();e.clear();check("immediate overflow",!assemble("LI R1, 600\n",p,e)&&!e.empty());
    p.clear();e.clear();check("undefined label",!assemble("JMP nowhere\n",p,e)&&!e.empty());
    p.clear();e.clear();check("bad memory address",!assemble("LD R1, 600\n",p,e)&&!e.empty());
    cout<<passed<<"/"<<total<<" tests passed.\n";return passed==total?0:1;
}

int main(int argc,char**argv) {
    if(argc>=2&&string(argv[1])=="--test")return tests();
    if(argc<2){cerr<<"Usage: ./picoasm <file.pasm> | --test\n";return 1;}
    string source;if(!loadFile(argv[1],source)){cerr<<"Unable to open "<<argv[1]<<'\n';return 1;}
    vector<Word> p;vector<string> errors;if(!assemble(source,p,errors)){for(auto&e:errors)cerr<<e<<'\n';return 1;}
    Machine m;string runtime;if(!m.run(p,runtime)){cerr<<"Runtime error: "<<runtime<<'\n';return 1;}cout<<m.output;return 0;
}
