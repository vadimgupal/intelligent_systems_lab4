//#include <iostream>
//#include <vector>
//#include <iomanip>
//#include <string>
//
//using namespace std;
//
//struct Move {
//    // Полный путь для отладки (первый — старт, последний — финиш).
//    vector<pair<int, int>> path;
//    bool isJump = false;
//};
//
//struct Config {
//    int N = 8;                 // размер доски
//    bool diagonal = false;     // true = 8-напр., false = 4-напр.
//    int homeH = 3;             // высота стартового дома (3 или 3/4 в зависимости от формы)
//    int homeW = 3;             // ширина стартового дома (3 или 4)
//    int aiDepth = 3;           // глубина ИИ
//    // параметры для предварительного завершения игры
//    bool useMoveLimits = false;
//    int limitOwnHome = 40;     
//    int limitDiagLeave = 30;   
//    int limitCompare = 80; 
//};
//
//struct Board {
//    int N;
//    vector<int> g; // 0=пусто, 1=P1, 2=P2
//    // множества клеток «домов»
//    vector<pair<int, int>> home1;
//    vector<pair<int, int>> home2;
//    // Быстрые проверки принадлежности дому:
//    vector<vector<char>> inHome1, inHome2;
//
//    Board() = default;
//
//    Board(int n) : N(n), g(n* n, 0), inHome1(n, vector<char>(n, 0)), inHome2(n, vector<char>(n, 0)) {}
//
//    int& at(int r, int c) { return g[r * N + c]; }
//    int  at(int r, int c) const { return g[r * N + c]; }
//
//    static vector<pair<int, int>> directions(bool diag) {
//        if (diag) {
//            return { {1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1} };
//        }
//        else {
//            return { {1,0},{-1,0},{0,1},{0,-1} };
//        }
//    }
//
//    bool inside(int r, int c) const { return r >= 0 && r < N && c >= 0 && c < N; }
//
//    bool allInOppHome(int player) const {
//        const auto& oppHome = (player == 1 ? inHome2 : inHome1);
//        for (int r = 0; r < N; r++)
//            for (int c = 0; c < N; c++)
//                if (at(r, c) == player && !oppHome[r][c]) return false;
//        return true;
//    }
//
//    int countInOwnHome(int player) const {
//        const auto& own = (player == 1 ? inHome1 : inHome2);
//        int cnt = 0;
//        for (int r = 0; r < N; r++)
//            for (int c = 0; c < N; c++)
//                if (at(r, c) == player && own[r][c]) cnt++;
//        return cnt;
//    }
//
//    int countOutsideHome(int player) const {
//        const auto& own = (player == 1 ? inHome1 : inHome2);
//        int cnt = 0;
//        for (int r = 0; r < N; r++)
//            for (int c = 0; c < N; c++)
//                if (at(r, c) == player && !own[r][c]) cnt++;
//        return cnt;
//    }
//};
//
//struct Game {
//    Config cfg;
//    Board  b;
//    int currentPlayer = 1;
//    long long moveNumber = 0; // номер полухода (ply)
//
//    Game(const Config& cfg) : cfg(cfg), b(cfg.N) {
//        // Заполнить дома по прямоугольнику в углах: [0..homeH), [0..homeW) для P1,
//        // и зеркально справа-снизу для P2.
//        for (int r = 0; r < cfg.homeH; r++)
//            for (int c = 0; c < cfg.homeW; c++) {
//                b.home1.push_back({ r,c });
//                b.inHome1[r][c] = 1;
//            }
//        for (int r = 0; r < cfg.homeH; r++)
//            for (int c = 0; c < cfg.homeW; c++) {
//                int rr = b.N - 1 - r;
//                int cc = b.N - 1 - c;
//                b.home2.push_back({ rr,cc });
//                b.inHome2[rr][cc] = 1;
//            }
//        // Расстановка фишек
//        for (auto [r, c] : b.home1) b.at(r, c) = 1;
//        for (auto [r, c] : b.home2) b.at(r, c) = 2;
//    }
//
//    vector<Move> generateMoves(int player) const {
//        vector<Move> res;
//        auto dirs = Board::directions(cfg.diagonal);
//
//        for (int r = 0; r < b.N; r++) {
//            for (int c = 0; c < b.N; c++) {
//                if (b.at(r, c) != player) continue;
//
//                // соседняя клетка
//                for (auto [dr, dc] : dirs) {
//                    int nr = r + dr, nc = c + dc;
//                    if (b.inside(nr, nc) && b.at(nr, nc) == 0) {
//                        Move m; m.isJump = false;
//                        m.path = { {r,c},{nr,nc} };
//                        res.push_back(m);
//                    }
//                }
//                // прыжки: DFS по «через одну» с запретом циклов
//                vector<vector<char>> used(b.N, vector<char>(b.N, 0));
//                used[r][c] = 1;
//                dfsJumps(player, r, c, r, c, used, res);
//            }
//        }
//        return res;
//    }
//
//    void dfsJumps(int player, int sr, int sc, int r, int c,
//        vector<vector<char>>& used, vector<Move>& out) const {
//        auto dirs = Board::directions(cfg.diagonal);
//        //bool any = false;
//        for (auto [dr, dc] : dirs) {
//            int mr = r + dr, mc = c + dc;           // через что прыгаем
//            int tr = r + 2 * dr, tc = c + 2 * dc;       // куда приземляемся
//            if (!b.inside(tr, tc) || !b.inside(mr, mc)) continue;
//            if (b.at(mr, mc) == 0) continue;         // нечего перепрыгивать
//            if (b.at(tr, tc) != 0) continue;         // место занято
//            if (used[tr][tc]) continue;           // не ходим по кругу
//
//            //any = true;
//            used[tr][tc] = 1;
//            // фиксируем как допустимый конец текущей цепочки:
//            Move m; m.isJump = true; m.path = { {sr,sc},{tr,tc} };
//            out.push_back(m);
//            // продолжаем цепочку
//            dfsJumps(player, sr, sc, tr, tc, used, out);
//            used[tr][tc] = 0;
//        }
//        //(void)any;
//    }
//
//    void applyMove(const Move& m) {
//        auto [sr, sc] = m.path.front();
//        auto [tr, tc] = m.path.back();
//        int p = b.at(sr, sc);
//        b.at(sr, sc) = 0;
//        b.at(tr, tc) = p;
//        currentPlayer = 3 - currentPlayer;
//        moveNumber++;
//    }
//
//    // Простая эвристика для минимакса:
//    // «приблизить свои к чужому дому и отдалить чужие от нашего»
//    double evaluate() const {
//        auto manh = [&](int r, int c, int R, int C) {
//            return abs(r - R) + abs(c - C);
//            };
//        // целевые «центры» домов — для грубой оценки
//        auto center = [&](const vector<pair<int, int>>& cells) {
//            double sr = 0, sc = 0;
//            for (auto [r, c] : cells) { sr += r; sc += c; }
//            sr /= max(1, (int)cells.size());
//            sc /= max(1, (int)cells.size());
//            return pair<double, double>{sr, sc};
//            };
//        auto [t1r, t1c] = center(b.home2); // куда стремится P1
//        auto [t2r, t2c] = center(b.home1); // куда стремится P2
//
//        double s1 = 0, s2 = 0;
//        for (int r = 0; r < b.N; r++) {
//            for (int c = 0; c < b.N; c++) {
//                if (b.at(r, c) == 1) s1 += hypot(r - t1r, c - t1c);
//                if (b.at(r, c) == 2) s2 += hypot(r - t2r, c - t2c);
//            }
//        }
//        // чем меньше s1 и больше s2 — тем лучше для P1.
//        return (s2 - s1);
//    }
//
//    bool terminal(int& winner) const {
//        if (b.allInOppHome(1)) { winner = 1; return true; }
//        if (b.allInOppHome(2)) { winner = 2; return true; }
//        // Упрощённо игнорируем спец-правила 30/40/80 по умолчанию.
//        return false;
//    }
//
//    // Минимакс c alpha-beta
//    double alphabeta(int depth, double alpha, double beta, bool maximize, int& winnerOut) {
//        int winner;
//        if (terminal(winner)) {
//            winnerOut = winner;
//            if (winner == 1) return 1e9;
//            if (winner == 2) return -1e9;
//        }
//        if (depth == 0) {
//            return evaluate();
//        }
//        auto moves = generateMoves(currentPlayer);
//        if (moves.empty()) {
//            // паса нет: если ходить некуда — плохо для текущего
//            return maximize ? -1e8 : 1e8;
//        }
//
//        // Сохранить/откатить состояние
//        int savedPlayer = currentPlayer;
//        auto savedGrid = b.g;
//
//        if (maximize) {
//            double best = -1e18;
//            for (const auto& m : moves) {
//                applyMove(m);
//                int dummy = 0;
//                double val = alphabeta(depth - 1, alpha, beta, false, dummy);
//                // откат
//                b.g = savedGrid;
//                currentPlayer = savedPlayer;
//
//                best = max(best, val);
//                alpha = max(alpha, val);
//                if (beta <= alpha) break;
//            }
//            return best;
//        }
//        else {
//            double best = 1e18;
//            for (const auto& m : moves) {
//                applyMove(m);
//                int dummy = 0;
//                double val = alphabeta(depth - 1, alpha, beta, true, dummy);
//                b.g = savedGrid;
//                currentPlayer = savedPlayer;
//
//                best = min(best, val);
//                beta = min(beta, val);
//                if (beta <= alpha) break;
//            }
//            return best;
//        }
//    }
//
//    Move bestMoveFor(int depth) {
//        auto moves = generateMoves(currentPlayer);
//        if (moves.empty()) return Move{};
//        double bestVal = (currentPlayer == 1 ? -1e18 : 1e18);
//        Move best = moves.front();
//
//        int savedPlayer = currentPlayer;
//        auto savedGrid = b.g;
//
//        for (const auto& m : moves) {
//            applyMove(m);
//            int dummy = 0;
//            double val = alphabeta(depth - 1, -1e18, 1e18, currentPlayer == 1, dummy);
//            b.g = savedGrid;
//            currentPlayer = savedPlayer;
//
//            if (savedPlayer == 1) {
//                if (val > bestVal) {
//                    bestVal = val;
//                    best = m; 
//                }
//            }
//            else {
//                if (val < bestVal) { 
//                    bestVal = val;
//                    best = m;
//                }
//            }
//        }
//        return best;
//    }
//
//    void print() const {
//        cout << "   ";
//        for (int c = 0; c < b.N; c++) cout << setw(2) << (c + 1) << ' ';
//        cout << "\n";
//        for (int r = 0; r < b.N; r++) {
//            cout << setw(2) << (r + 1) << ' ';
//            for (int c = 0; c < b.N; c++) {
//                char ch = '.';
//                if (b.at(r, c) == 1) ch = 'X';
//                if (b.at(r, c) == 2) ch = 'O';
//                cout << ' ' << ch << ' ';
//            }
//            cout << '\n';
//        }
//    }
//
//    bool isLegalHumanMove(int fr, int fc, int tr, int tc, Move& out) const {
//        // Сгенерим все допустимые ходы и проверим совпадение по from->to.
//        auto moves = generateMoves(currentPlayer);
//        for (const auto& m : moves) {
//            auto s = m.path.front();
//            auto e = m.path.back();
//            if (s.first == fr && s.second == fc && e.first == tr && e.second == tc) {
//                out = m;
//                return true;
//            }
//        }
//        return false;
//    }
//};
//
//static int askIntInSet(const string& prompt, const vector<int>& allowed, int defVal) {
//    while (true) {
//        cout << prompt;
//        string line; getline(cin, line);
//        if (line.empty()) return defVal;
//        try {
//            int v = stoi(line);
//            if (find(allowed.begin(), allowed.end(), v) != allowed.end()) return v;
//        }
//        catch (...) {}
//        cout << "Введите одно из: ";
//        for (size_t i = 0; i < allowed.size(); ++i) {
//            cout << allowed[i] << (i + 1 < allowed.size() ? ", " : "");
//        }
//        cout << " (пусто = " << defVal << ")\n";
//    }
//}
//
//int main() {
//    setlocale(LC_ALL, "ru");
//
//    Config cfg;
//
//    cout << "=== Уголки (Halma) ===\n";
//    cout << "Размер доски (обычно 8) [Enter=8]: ";
//    {
//        string s; getline(cin, s);
//        if (!s.empty()) {
//            int v = max(6, min(16, atoi(s.c_str())));
//            cfg.N = v;
//        }
//    }
//    // Режим хода
//    int diag = askIntInSet("Режим ходов: 0=классические (4-напр.), 1=диагональные (8-напр.) [Enter=0]: ",
//        { 0,1 }, 0);
//    cfg.diagonal = (diag == 1);
//    // Дом 3x3 или 3x4
//    int shape = askIntInSet("Дом: 1=3x3, 2=3x4 [Enter=1]: ", { 1,2 }, 1);
//    if (shape == 1) { cfg.homeH = 3; cfg.homeW = 3; }
//    else { cfg.homeH = 3; cfg.homeW = 4; }
//
//    // Кто ходит первым
//    int first = askIntInSet("Кто ходит первым: 1=Вы(X), 2=ИИ(O) [Enter=1]: ", { 1,2 }, 1);
//
//    // Глубина ИИ
//    cout << "Глубина поиска ИИ [Enter=3]: ";
//    {
//        string s; getline(cin, s);
//        if (!s.empty()) {
//            cfg.aiDepth = max(1, min(6, atoi(s.c_str())));
//        }
//    }
//
//    Game game(cfg);
//    game.currentPlayer = (first == 1 ? 1 : 2);
//
//    cout << "\nX = Игрок, O = ИИ\n";
//    game.print();
//
//    while (true) {
//        int winner = 0;
//        if (game.terminal(winner)) {
//            cout << "\nИгра окончена. Победил: " << (winner == 1 ? "Игрок (X)" : "ИИ (O)") << "\n";
//            break;
//        }
//
//        if (game.currentPlayer == 1) {
//            cout << "\nВаш ход (формат: from_row from_col to_row to_col), например: 2 2 3 3\n";
//            cout << "Введите: ";
//            int fr, fc, tr, tc;
//            if (!(cin >> fr >> fc >> tr >> tc)) {
//                cout << "Ввод завершён.\n";
//                break;
//            }
//            string dummy; getline(cin, dummy);
//            fr--; fc--; tr--; tc--;
//            Move m;
//            if (!game.b.inside(fr, fc) || !game.b.inside(tr, tc)) {
//                cout << "Координаты вне доски. Повторите.\n";
//                continue;
//            }
//            if (game.b.at(fr, fc) != 1) {
//                cout << "На старте нет вашей фишки X.\n";
//                continue;
//            }
//            if (!game.isLegalHumanMove(fr, fc, tr, tc, m)) {
//                cout << "Такой ход недопустим (нет прямого шага или цепочки прыжков в эту клетку за 1 ход).\n";
//                continue;
//            }
//            game.applyMove(m);
//            game.print();
//        }
//        else {
//            cout << "\nХод ИИ...\n";
//            Move bm = game.bestMoveFor(cfg.aiDepth);
//            if (bm.path.empty()) {
//                cout << "ИИ не нашёл ход. Похоже, патовая ситуация.\n";
//                break;
//            }
//            auto [sr, sc] = bm.path.front();
//            auto [tr, tc] = bm.path.back();
//            cout << "ИИ: (" << (sr + 1) << ' ' << (sc + 1) << ") -> ("
//                << (tr + 1) << ' ' << (tc + 1) << ")"
//                << (bm.isJump ? " [прыжок]" : " [шаг]") << "\n";
//            game.applyMove(bm);
//            game.print();
//        }
//    }
//
//    return 0;
//}
#include<iostream>
#include<vector>
using namespace std;
const int64_t mod = 1e9 + 7;

int64_t fastpow(int64_t a, int64_t e) {
	int64_t r = 1;
	while (e) {
		 if (e % 2 == 1) {
			 r = (r * a) % mod;
		}
		a = (a * a) % mod;
		e /= 2;
	}
	return r;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	cin >> n >> k;
	int N = n + k + 5;
	vector<int64_t> fact(N, 1ll), invfact(N, 1ll);
	for (int i = 1; i < N; i++) {
		fact[i] = (fact[i - 1] * i) % mod;
	}
	invfact[N - 1] = fastpow(fact[N - 1], mod - 2);
	for (int i = N - 2; i >= 0; i--) {
		invfact[i] = (invfact[i + 1] * (i + 1)) % mod;
	}
	auto C = [&](int c_n, int c_k) {
		if (c_k < 0 || c_k > c_n) return 0ll;
		return ((fact[c_n] * invfact[c_k]) % mod * invfact[c_n - c_k]) % mod;
		};
	vector<int64_t> dp0(n + 1, 0), dp1(n + 1, 0);
	dp0[0] = 1;
	for (int j = 1; j <= n; j++) {
		fill(dp1.begin(), dp1.end(), 0);
		for (int i = 0; i <= n; i++) {
			if (dp0[i] == 0) continue;
			int count = 0;
			for (int s = i; s <= n; s += j) {
				dp1[s] = (dp1[s] + dp0[i] * C(count + k - 1, k - 1)) % mod;
				count++;
			}
		}
		dp0.swap(dp1);
	}
	cout << dp0[n] << '\n';
}