#include <algorithm>
#include <cctype>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;
namespace fs = filesystem;

struct LineCov {
    string code;
    long long hits = -1; // -1 = non-executable, 0 = uncovered, >0 = covered
};

struct FileCov {
    string displayPath;
    map<size_t, LineCov> lines;
    size_t executable = 0;
    size_t covered = 0;

    double percent() const noexcept {
        if (executable == 0) return 100.0;
        return static_cast<double>(covered) * 100.0 / static_cast<double>(executable);
    }
};

static string normalizePath(string p) {
    for (char& c : p) {
        if (c == '\\') c = '/';
    }
    while (p.size() >= 2 && p[0] == '.' && p[1] == '/') {
        p.erase(0, 2);
    }
    return p;
}

static bool isTrackedProjectFile(const string& rawSource) {
    const string p = normalizePath(rawSource);
    if (p.find("data_structures/") != string::npos) return true;
    return p == "value.hpp" || p == "value.cpp" ||
           p == "database.hpp" || p == "database.cpp";
}

static string extractCanonicalName(const string& rawSource) {
    const string p = normalizePath(rawSource);
    const size_t dsPos = p.find("data_structures/");
    if (dsPos != string::npos) {
        return p.substr(dsPos);
    }
    const size_t slashPos = p.rfind('/');
    if (slashPos != string::npos) {
        return p.substr(slashPos + 1);
    }
    return p;
}

static string htmlEscape(const string& s) {
    string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            default: out += c; break;
        }
    }
    return out;
}

static string sanitizeHtmlName(const string& name) {
    string out = name;
    for (char& c : out) {
        if (c == '/' || c == '\\' || c == ':') {
            c = '_';
        }
    }
    return out + ".html";
}

static string trimLeft(const string& s) {
    size_t i = 0;
    while (i < s.size() && isspace(static_cast<unsigned char>(s[i])) != 0) {
        ++i;
    }
    return s.substr(i);
}

static void parseGcovFile(const fs::path& gcovPath, map<string, FileCov>& files) {
    ifstream in(gcovPath);
    if (!in.is_open()) return;

    string currentSource;
    bool tracked = false;
    string line;

    while (getline(in, line)) {
        const size_t firstColon = line.find(':');
        if (firstColon == string::npos) continue;
        const size_t secondColon = line.find(':', firstColon + 1);
        if (secondColon == string::npos) continue;

        const string countStr = trimLeft(line.substr(0, firstColon));
        const string lineNoStr = trimLeft(line.substr(firstColon + 1, secondColon - firstColon - 1));
        const string rest = line.substr(secondColon + 1);

        size_t lineNo = 0;
        try {
            lineNo = static_cast<size_t>(stoull(lineNoStr));
        } catch (...) {
            continue;
        }

        if (lineNo == 0) {
            if (rest.rfind("Source:", 0) == 0) {
                currentSource = rest.substr(7);
                tracked = isTrackedProjectFile(currentSource);
                if (tracked) {
                    const string canon = extractCanonicalName(currentSource);
                    files[canon].displayPath = canon;
                }
            }
            continue;
        }

        if (!tracked) continue;

        const string canon = extractCanonicalName(currentSource);
        LineCov& lc = files[canon].lines[lineNo];
        if (lc.code.empty()) {
            lc.code = rest;
        }

        if (countStr == "-") {
            // Non-executable unless already marked executable in another TU
        } else if (countStr.rfind("#####", 0) == 0 || countStr.rfind("=====", 0) == 0) {
            if (lc.hits < 0) {
                lc.hits = 0;
            }
        } else {
            try {
                string cleaned = countStr;
                if (!cleaned.empty() && cleaned.back() == '*') {
                    cleaned.pop_back();
                }
                const long long val = stoll(cleaned);
                if (lc.hits < val) {
                    lc.hits = val;
                }
            } catch (...) {
            }
        }
    }
}

static void writeFilePage(const fs::path& outDir, const FileCov& fc) {
    const fs::path outPath = outDir / sanitizeHtmlName(fc.displayPath);
    ofstream out(outPath);
    const double pct = fc.percent();

    out << "<!DOCTYPE html>\n<html lang=\"ru\">\n<head>\n"
        << "<meta charset=\"UTF-8\">\n"
        << "<title>Coverage: " << htmlEscape(fc.displayPath) << "</title>\n"
        << "<style>\n"
        << "body{font-family:Segoe UI,Arial,sans-serif;background:#0f172a;color:#e2e8f0;margin:0;padding:24px;}\n"
        << "a{color:#38bdf8;text-decoration:none;}\n"
        << ".header{background:#1e293b;padding:16px 20px;border-radius:10px;margin-bottom:18px;display:flex;justify-content:space-between;align-items:center;}\n"
        << ".badge{padding:6px 12px;border-radius:999px;font-weight:700;background:" << (pct >= 85.0 ? "#166534;color:#dcfce7" : "#991b1b;color:#fee2e2") << ";}\n"
        << "table{width:100%;border-collapse:collapse;font-family:Consolas,monospace;font-size:13px;background:#1e293b;border-radius:10px;overflow:hidden;}\n"
        << "td{padding:2px 10px;white-space:pre;vertical-align:top;}\n"
        << ".ln{width:54px;text-align:right;color:#94a3b8;border-right:1px solid #334155;user-select:none;}\n"
        << ".hits{width:70px;text-align:right;color:#cbd5e1;border-right:1px solid #334155;user-select:none;}\n"
        << ".cov{background:rgba(34,197,94,0.18);}\n"
        << ".uncov{background:rgba(239,68,68,0.28);}\n"
        << ".nonexec{color:#94a3b8;}\n"
        << "</style>\n</head>\n<body>\n"
        << "<div class=\"header\"><div><a href=\"index.html\">&larr; Назад к сводке</a>"
        << "<h2 style=\"margin:6px 0 0\">" << htmlEscape(fc.displayPath) << "</h2></div>"
        << "<div class=\"badge\">" << fixed << setprecision(2) << pct << "% ("
        << fc.covered << " / " << fc.executable << " строк)</div></div>\n"
        << "<table>\n";

    for (const auto& kv : fc.lines) {
        const size_t ln = kv.first;
        const LineCov& lc = kv.second;
        string cls = "nonexec";
        string hitsText = "";
        if (lc.hits > 0) {
            cls = "cov";
            hitsText = to_string(lc.hits) + "x";
        } else if (lc.hits == 0) {
            cls = "uncov";
            hitsText = "0";
        }
        out << "<tr class=\"" << cls << "\">"
            << "<td class=\"ln\">" << ln << "</td>"
            << "<td class=\"hits\">" << hitsText << "</td>"
            << "<td>" << htmlEscape(lc.code) << "</td></tr>\n";
    }

    out << "</table>\n</body>\n</html>\n";
}

int main(int argc, char* argv[]) {
    const fs::path searchDir = (argc > 1) ? fs::path(argv[1]) : fs::current_path();
    const fs::path outDir = (argc > 2) ? fs::path(argv[2]) : (searchDir / "coverage_html");

    map<string, FileCov> files;
    for (const auto& entry : fs::directory_iterator(searchDir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".gcov") {
            parseGcovFile(entry.path(), files);
        }
    }

    if (files.empty()) {
        cerr << "Error: no project .gcov files found in " << searchDir << '\n';
        return 1;
    }

    size_t totalExec = 0;
    size_t totalCov = 0;
    for (auto& kv : files) {
        FileCov& fc = kv.second;
        fc.executable = 0;
        fc.covered = 0;
        for (const auto& lineKv : fc.lines) {
            if (lineKv.second.hits >= 0) {
                ++fc.executable;
                if (lineKv.second.hits > 0) {
                    ++fc.covered;
                }
            }
        }
        totalExec += fc.executable;
        totalCov += fc.covered;
    }

    fs::create_directories(outDir);
    for (const auto& kv : files) {
        writeFilePage(outDir, kv.second);
    }

    const double totalPct = (totalExec == 0)
                                ? 100.0
                                : static_cast<double>(totalCov) * 100.0 / static_cast<double>(totalExec);

    ofstream idx(outDir / "index.html");
    idx << "<!DOCTYPE html>\n<html lang=\"ru\">\n<head>\n"
        << "<meta charset=\"UTF-8\">\n"
        << "<title>ЛР3 — Отчёт о покрытии кода тестами (C++)</title>\n"
        << "<style>\n"
        << "body{font-family:Segoe UI,Arial,sans-serif;background:#0f172a;color:#e2e8f0;margin:0;padding:32px;}\n"
        << ".card{background:#1e293b;border-radius:12px;padding:24px;margin-bottom:24px;box-shadow:0 8px 24px rgba(0,0,0,0.3);}\n"
        << "h1{margin:0 0 8px;font-size:24px;}\n"
        << ".bar-bg{background:#334155;height:18px;border-radius:9px;overflow:hidden;margin-top:12px;}\n"
        << ".bar-fill{height:100%;background:" << (totalPct >= 85.0 ? "#22c55e" : "#ef4444") << ";width:" << fixed << setprecision(1) << totalPct << "%;}\n"
        << "table{width:100%;border-collapse:collapse;margin-top:12px;}\n"
        << "th,td{padding:10px 14px;text-align:left;border-bottom:1px solid #334155;}\n"
        << "th{color:#94a3b8;font-weight:600;}\n"
        << "a{color:#38bdf8;text-decoration:none;font-weight:600;}\n"
        << ".ok{color:#4ade80;font-weight:700;} .low{color:#f87171;font-weight:700;}\n"
        << "</style>\n</head>\n<body>\n"
        << "<div class=\"card\">\n"
        << "<h1>Отчёт о покрытии кода юнит-тестами (ЛР3, Задание 2, C++)</h1>\n"
        << "<div>Вариант 15 &bull; Требуемый порог: <strong>85.00%</strong> &bull; Итоговое покрытие: "
        << "<span class=\"" << (totalPct >= 85.0 ? "ok" : "low") << "\">"
        << fixed << setprecision(2) << totalPct << "%</span> ("
        << totalCov << " / " << totalExec << " исполняемых строк)</div>\n"
        << "<div class=\"bar-bg\"><div class=\"bar-fill\"></div></div>\n"
        << "</div>\n<div class=\"card\">\n"
        << "<h2>Детализация по файлам проекта</h2>\n"
        << "<table><thead><tr><th>Файл</th><th>Покрыто строк</th><th>Всего строк</th><th>Покрытие</th></tr></thead><tbody>\n";

    cout << "\n==================== Сводка покрытия (gcov) ====================\n";
    for (const auto& kv : files) {
        const FileCov& fc = kv.second;
        const double pct = fc.percent();
        cout << left << setw(38) << fc.displayPath
             << right << setw(6) << fc.covered << " / "
             << setw(6) << fc.executable << "   "
             << fixed << setprecision(2) << pct << "%\n";

        idx << "<tr><td><a href=\"" << sanitizeHtmlName(fc.displayPath) << "\">"
            << htmlEscape(fc.displayPath) << "</a></td>"
            << "<td>" << fc.covered << "</td>"
            << "<td>" << fc.executable << "</td>"
            << "<td class=\"" << (pct >= 85.0 ? "ok" : "low") << "\">"
            << fixed << setprecision(2) << pct << "%</td></tr>\n";
    }
    cout << "----------------------------------------------------------------\n";
    cout << left << setw(38) << "TOTAL"
         << right << setw(6) << totalCov << " / "
         << setw(6) << totalExec << "   "
         << fixed << setprecision(2) << totalPct << "%\n";
    cout << "HTML-отчёт сохранён в: " << (outDir / "index.html").string() << '\n';

    idx << "</tbody></table>\n</div>\n</body>\n</html>\n";
    return totalPct >= 85.0 ? 0 : 1;
}
