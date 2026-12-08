#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct FileStats {
    string name;
    int covered;
    int total;
};

static string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t')) {
        ++start;
    }
    return s.substr(start);
}

static string htmlEscape(const string& s) {
    string out;
    out.reserve(s.size());
    for (char ch : s) {
        if (ch == '&') {
            out += "&amp;";
        } else if (ch == '<') {
            out += "&lt;";
        } else if (ch == '>') {
            out += "&gt;";
        } else {
            out += ch;
        }
    }
    return out;
}

static bool processGcovFile(const string& gcovPath, const string& htmlOutPath,
                            FileStats& stats) {
    ifstream in(gcovPath);
    if (!in) {
        return false;
    }
    ofstream out(htmlOutPath);
    if (!out) {
        return false;
    }

    out << "<!DOCTYPE html><html><head><meta charset='utf-8'><title>"
        << htmlEscape(stats.name)
        << "</title><style>"
        << "body{font-family:Consolas,monospace;font-size:13px;margin:20px;}"
        << ".cov{background:#d4f8d4;}.uncov{background:#ffd6d6;}.na{color:#666;}"
        << "pre{margin:0;padding:1px 6px;}</style></head><body><h2>"
        << htmlEscape(stats.name) << "</h2>\n";

    string line;
    stats.covered = 0;
    stats.total = 0;
    while (getline(in, line)) {
        size_t c1 = line.find(':');
        if (c1 == string::npos) {
            continue;
        }
        size_t c2 = line.find(':', c1 + 1);
        if (c2 == string::npos) {
            continue;
        }
        string countStr = trim(line.substr(0, c1));
        string lineNum = trim(line.substr(c1 + 1, c2 - c1 - 1));
        if (lineNum == "0") {
            continue;
        }

        string cls = "na";
        if (countStr == "#####" || countStr == "=====") {
            ++stats.total;
            cls = "uncov";
        } else if (countStr != "-") {
            ++stats.total;
            ++stats.covered;
            cls = "cov";
        }
        out << "<pre class='" << cls << "'>" << htmlEscape(line) << "</pre>\n";
    }
    out << "</body></html>\n";
    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Usage: gcov_html <gcov_dir> <html_dir> <src1> ..." << endl;
        return 1;
    }

    string gcovDir = argv[1];
    string htmlDir = argv[2];
    int totalCovered = 0;
    int totalLines = 0;

    ofstream indexOut(htmlDir + "/index.html");
    if (!indexOut) {
        cerr << "Cannot write " << htmlDir << "/index.html" << endl;
        return 1;
    }

    indexOut << "<!DOCTYPE html><html><head><meta charset='utf-8'>"
             << "<title>Coverage Report (Variant 15)</title>"
             << "<style>body{font-family:Segoe UI,sans-serif;margin:24px;}"
             << "table{border-collapse:collapse;min-width:460px;}"
             << "th,td{border:1px solid #ccc;padding:8px 12px;text-align:left;}"
             << ".ok{color:#156d15;font-weight:bold;}.low{color:#b00020;font-weight:bold;}"
             << "</style></head><body><h1>Code Coverage Report</h1>"
             << "<table><tr><th>File</th><th>Lines</th><th>Coverage</th></tr>\n";

    for (int i = 3; i < argc; ++i) {
        FileStats st;
        st.name = argv[i];
        st.covered = 0;
        st.total = 0;

        string gcovFile = gcovDir + "/" + st.name + ".gcov";
        string pageName = st.name + ".html";
        if (!processGcovFile(gcovFile, htmlDir + "/" + pageName, st)) {
            cerr << "Missing gcov file: " << gcovFile << endl;
            return 1;
        }
        double pct = st.total > 0 ? (100.0 * st.covered / st.total) : 100.0;
        totalCovered += st.covered;
        totalLines += st.total;

        cout << left << setw(24) << st.name << " : " << fixed
             << setprecision(2) << pct << "% (" << st.covered << "/" << st.total
             << ")" << endl;

        indexOut << "<tr><td><a href='" << pageName << "'>" << htmlEscape(st.name)
                 << "</a></td><td>" << st.covered << "/" << st.total
                 << "</td><td class='" << (pct >= 85.0 ? "ok" : "low") << "'>"
                 << fixed << setprecision(2) << pct << "%</td></tr>\n";
    }

    double overallPct = totalLines > 0 ? (100.0 * totalCovered / totalLines) : 100.0;
    cout << "TOTAL COVERAGE           : " << fixed << setprecision(2)
         << overallPct << "% (" << totalCovered << "/" << totalLines << ")"
         << endl;

    indexOut << "<tr><th>TOTAL</th><th>" << totalCovered << "/" << totalLines
             << "</th><th class='" << (overallPct >= 85.0 ? "ok" : "low")
             << "'>" << fixed << setprecision(2) << overallPct
             << "%</th></tr></table></body></html>\n";

    return (overallPct >= 85.0) ? 0 : 2;
}
