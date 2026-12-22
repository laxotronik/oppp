#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <limits>

using namespace std;
using Clock = chrono::steady_clock;

bool isLetter(char c) { return c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z'; }
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isSpace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
bool isPunct(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' ||
           c == ':' || c == '-' || c == '(' || c == ')' || c == '"' ||
           c == '\'' || c == '[' || c == ']' || c == '{' || c == '}';
}
char lowerAscii(char c) { return c >= 'A' && c <= 'Z' ? char(c - 'A' + 'a') : c; }
char upperAscii(char c) { return c >= 'a' && c <= 'z' ? char(c - 'a' + 'A') : c; }

string readKeyboard() {
    cout << "Введите текст (после последнего слова поставьте точку):\n";
    string s;
    getline(cin, s);
    return s;
}

bool readFile(string& s) {
    string path;
    cout << "Путь к текстовому файлу: ";
    getline(cin, path);
    ifstream in(path);
    if (!in) return false;
    string line;
    while (getline(in, line)) {
        if (!s.empty()) s += ' ';
        s += line;
    }
    return true;
}

string normalizeText(const string& s) {
    string out;
    bool pendingSpace = false;
    int punctRun = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (isSpace(c)) {
            pendingSpace = !out.empty();
            continue;
        }
        if (isPunct(c)) {
            if (pendingSpace && !out.empty() && out.back() != ' ') pendingSpace = false;
            if (c == '.' && !out.empty() && out.back() == ' ') out.pop_back();
            if (isPunct(c) && c != '.' && !out.empty() && isPunct(out.back())) continue;
            if (c == '.' && !out.empty() && out.back() == '.') continue;
            if (pendingSpace && !out.empty() && out.back() != ' ') out += ' ';
            pendingSpace = false;
            out += c;
            continue;
        }
        if (pendingSpace && !out.empty() && out.back() != ' ') out += ' ';
        pendingSpace = false;
        out += c;
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    // Приведение регистра внутри каждого слова.
    bool wordStart = true;
    for (char& c : out) {
        if (isLetter(c) || isDigit(c)) {
            if (wordStart && isLetter(c)) c = upperAscii(c);
            else if (isLetter(c)) c = lowerAscii(c);
            wordStart = false;
        } else {
            wordStart = true;
        }
    }
    return out;
}

vector<string> tokenizeManual(const string& s) {
    vector<string> words;
    string w;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (isLetter(c) || isDigit(c)) w += c;
        else if (!w.empty()) { words.push_back(w); w.clear(); }
    }
    if (!w.empty()) words.push_back(w);
    return words;
}

void showWords(const vector<string>& words, const string& title) {
    cout << "\n" << title << " (" << words.size() << "): ";
    if (words.empty()) cout << "(нет)";
    for (const auto& w : words) cout << w << " ";
    cout << '\n';
}

bool hasDigit(const string& w) {
    for (char c : w) if (isDigit(c)) return true;
    return false;
}
bool hasLetter(const string& w) {
    for (char c : w) if (isLetter(c)) return true;
    return false;
}
bool hasRepeatedChar(const string& w) {
    for (size_t i=0;i<w.size();++i)
        for (size_t j=i+1;j<w.size();++j)
            if (lowerAscii(w[i]) == lowerAscii(w[j])) return true;
    return false;
}
bool firstAppearsAgain(const string& w) {
    if (w.empty()) return false;
    for (size_t i=1;i<w.size();++i)
        if (lowerAscii(w[i]) == lowerAscii(w[0])) return true;
    return false;
}

void selectionTasks(const vector<string>& words) {
    vector<string> v;
    v = words; reverse(v.begin(), v.end()); showWords(v, "Слова в обратном порядке");
    v = words;
    sort(v.begin(), v.end(), [](const string& a, const string& b) {
        size_t n = min(a.size(), b.size());
        for (size_t i=0;i<n;++i) {
            char x=lowerAscii(a[i]), y=lowerAscii(b[i]);
            if (x != y) return x < y;
        }
        return a.size() < b.size();
    });
    showWords(v, "Слова в алфавитном порядке");
    v.clear(); for (const auto& w:words) if (!hasDigit(w)) v.push_back(w);
    showWords(v, "Слова без цифр");
    v.clear(); for (const auto& w:words) if (hasRepeatedChar(w)) v.push_back(w);
    showWords(v, "Слова с повторяющимися символами");
    v.clear(); for (const auto& w:words) if (firstAppearsAgain(w)) v.push_back(w);
    showWords(v, "Слова, где первая буква встречается повторно");
    v.clear();
    for (const auto& w:words) if (hasLetter(w) && !hasDigit(w)) v.push_back(w);
    for (const auto& w:words) if (!hasLetter(w) && hasDigit(w)) v.push_back(w);
    for (const auto& w:words) if (hasLetter(w) && hasDigit(w)) v.push_back(w);
    showWords(v, "Сначала буквенные, затем цифровые, затем смешанные");
}

void transformTasks(const vector<string>& words) {
    vector<string> v=words;
    cout << "\n1) Первая буква прописная: ";
    for (auto& w:v) if (!w.empty()) w[0]=upperAscii(w[0]);
    for (auto& w:v) cout << w << ' '; cout << '\n';

    cout << "2) Длина каждого слова: ";
    for (const auto& w:words) cout << w << "=" << w.size() << " ";
    cout << '\n';

    string removeSet;
    cout << "3) Набор символов для удаления: ";
    getline(cin, removeSet);
    cout << "Результат: ";
    for (const auto& w:words) {
        string r;
        for (char c:w) {
            bool remove=false;
            for (char x:removeSet) if (c==x || lowerAscii(c)==lowerAscii(x)) remove=true;
            if (!remove) r+=c;
        }
        cout << r << ' ';
    }
    cout << '\n';

    cout << "4) Цифры заменены буквами (1=a ... 9=i, 0 остаётся 0): ";
    for (const auto& w:words) {
        string r;
        for(char c:w) r += isDigit(c) && c!='0' ? char('a'+(c-'1')) : c;
        cout << r << ' ';
    }
    cout << '\n';

    cout << "5) Цифры в конце слов: ";
    for (const auto& w:words) {
        string letters, digits;
        for(char c:w) (isDigit(c)?digits:letters)+=c;
        cout << letters << digits << ' ';
    }
    cout << '\n';

    cout << "6) Вертикальный вывод:\n";
    for (const auto& w:words) {
        for(char c:w) cout << c << '\n';
        cout << "--\n";
    }

    cout << "7) Вывод в колонки:\n";
    int cols = words.size() > 20 ? 3 : 2;
    size_t rows = (words.size()+cols-1)/cols;
    size_t widths[3]={0,0,0};
    for(size_t i=0;i<words.size();++i) widths[i/rows]=max(widths[i/rows],words[i].size());
    for(size_t r=0;r<rows;++r) {
        for(int c=0;c<cols;++c) {
            size_t idx = c*rows+r;
            if(idx<words.size()) cout << setw((int)widths[c]) << words[idx] << "   ";
        }
        cout << '\n';
    }
}

vector<int> naiveSearch(const string& text, const string& pat) {
    vector<int> res;
    if(pat.empty()) return res;
    if(pat.size()>text.size()) return res;
    for(size_t i=0;i+pat.size()<=text.size();++i) {
        size_t j=0;
        while(j<pat.size() && text[i+j]==pat[j]) ++j;
        if(j==pat.size()) res.push_back((int)i);
    }
    return res;
}

vector<int> kmpSearch(const string& text, const string& pat) {
    vector<int> res;
    if(pat.empty()) return res;
    vector<int> lps(pat.size(),0);
    for(size_t i=1,len=0;i<pat.size();) {
        if(pat[i]==pat[len]) lps[i++]=++len;
        else if(len) len=lps[len-1];
        else lps[i++]=0;
    }
    size_t i=0,j=0;
    while(i<text.size()) {
        if(text[i]==pat[j]) { ++i; ++j; }
        if(j==pat.size()) { res.push_back((int)(i-j)); j=lps[j-1]; }
        else if(i<text.size() && text[i]!=pat[j]) {
            if(j) j=lps[j-1]; else ++i;
        }
    }
    return res;
}

// Boyer-Moore: эвристика плохого символа.
vector<int> boyerMooreSearch(const string& text, const string& pat) {
    vector<int> res;
    if(pat.empty() || pat.size()>text.size()) return res;
    int last[256];
    for(int& x:last) x=-1;
    for(size_t i=0;i<pat.size();++i) last[(unsigned char)pat[i]]=(int)i;
    size_t shift=0;
    while(shift<=text.size()-pat.size()) {
        int j=(int)pat.size()-1;
        while(j>=0 && pat[j]==text[shift+(size_t)j]) --j;
        if(j<0) {
            res.push_back((int)shift);
            if(shift+pat.size()<text.size()) {
                int next=last[(unsigned char)text[shift+pat.size()]];
                shift += pat.size()-(size_t)(next<0?-1:next);
            } else break;
        } else {
            int bad=last[(unsigned char)text[shift+(size_t)j]];
            int move=j-bad;
            shift += (size_t)(move>0?move:1);
        }
    }
    return res;
}

template<class F> long long benchmark(F f, int repeats) {
    auto t1=Clock::now();
    for(int i=0;i<repeats;++i) f();
    auto t2=Clock::now();
    return chrono::duration_cast<chrono::nanoseconds>(t2-t1).count()/repeats;
}

void substringSearch(const string& text) {
    string pat;
    cout << "Введите подстроку для поиска: ";
    getline(cin,pat);
    if(pat.empty()) { cout << "Пустая подстрока не допускается.\n"; return; }
    vector<int> a=naiveSearch(text,pat), b=kmpSearch(text,pat), c=boyerMooreSearch(text,pat);
    auto print=[&](const char* name,const vector<int>& p) {
        cout << name << " позиции (с 0): ";
        if(p.empty()) cout << "не найдены";
        for(int x:p) cout << x << ' ';
        cout << '\n';
    };
    print("Линейный поиск",a); print("КМП",b); print("Бойер-Мур",c);
    cout << "Совпадение результатов: " << ((a==b && b==c)?"ДА":"НЕТ") << '\n';
    int repeats=1000;
    if(text.size()>10000) repeats=100;
    auto tA=benchmark([&](){ volatile auto r=naiveSearch(text,pat); (void)r; },repeats);
    auto tB=benchmark([&](){ volatile auto r=kmpSearch(text,pat); (void)r; },repeats);
    auto tC=benchmark([&](){ volatile auto r=boyerMooreSearch(text,pat); (void)r; },repeats);
    cout << "Среднее время за один запуск ("<<repeats<<" прогонов):\n"
         << "Линейный: "<<tA<<" нс; КМП: "<<tB<<" нс; Бойер-Мур: "<<tC<<" нс\n";
}

void csvParserScenario() {
    cout << "Введите CSV-строку (пример: a,\"b,c\",d):\n";
    string s; getline(cin,s);
    vector<string> fields;
    string current;
    bool quoted=false;
    for(size_t i=0;i<s.size();++i) {
        char c=s[i];
        if(c=='"') {
            if(quoted && i+1<s.size() && s[i+1]=='"') { current+='"'; ++i; }
            else quoted=!quoted;
        } else if(c==',' && !quoted) {
            fields.push_back(current); current.clear();
        } else current+=c;
    }
    fields.push_back(current);
    cout << "Поля CSV:\n";
    for(size_t i=0;i<fields.size();++i) cout << i+1 << ": [" << fields[i] << "]\n";
    if(quoted) cout << "Предупреждение: обнаружена незакрытая кавычка.\n";
}

int main() {
    setlocale(LC_ALL,"");
    cout << "ОБРАБОТКА СТРОК И ПОСЛЕДОВАТЕЛЬНОСТЕЙ\n";
    cout << "1 - ввод с клавиатуры, 2 - ввод из файла: ";
    string choice; getline(cin,choice);
    string raw;
    if(choice=="2") {
        if(!readFile(raw)) { cout << "Не удалось открыть файл. Завершение.\n"; return 1; }
    } else raw=readKeyboard();
    string cleaned=normalizeText(raw);
    vector<string> words=tokenizeManual(cleaned);
    cout << "\nИсходный текст:\n" << raw << "\n";
    cout << "После редактирования:\n" << cleaned << "\n";
    cout << "Количество слов: " << words.size() << "\n";
    if(words.empty() || words.size()>50) {
        cout << "Предупреждение: по условию требуется от 1 до 50 слов.\n";
    }
    while(true) {
        cout << "\n========== МЕНЮ ==========\n"
             << "1. Показать очищенный текст и слова\n"
             << "2. Шесть заданий на выборку слов\n"
             << "3. Семь заданий на преобразование слов\n"
             << "4. Поиск подстроки (линейный, КМП, Бойер-Мур) и замеры\n"
             << "5. Индивидуальное задание: CSV-парсер с кавычками\n"
             << "6. Повторно отредактировать/разобрать исходный текст\n"
             << "0. Выход\nВыбор: ";
        string cmd; getline(cin,cmd);
        if(cmd=="0") break;
        if(cmd=="1") { cout << cleaned << '\n'; showWords(words,"Слова"); }
        else if(cmd=="2") selectionTasks(words);
        else if(cmd=="3") transformTasks(words);
        else if(cmd=="4") substringSearch(cleaned);
        else if(cmd=="5") csvParserScenario();
        else if(cmd=="6") {
            cout << "Введите новый текст:\n"; getline(cin,raw);
            cleaned=normalizeText(raw); words=tokenizeManual(cleaned);
            cout << "Обновлённый текст: " << cleaned << "\nСлов: " << words.size() << '\n';
        } else cout << "Неизвестный пункт меню.\n";
    }
    cout << "Работа завершена.\n";
    return 0;
}
