use std::cmp::Ordering;
use std::fmt;

const EPS: f64 = 1e-6;

#[derive(Debug, Clone)]
pub enum Value {
    Number(f64),
    Text(String),
}

impl Value {
    pub fn parse(s: &str) -> Self {
        if let Ok(v) = s.parse::<f64>() {
            if v.is_finite() {
                return Self::Number(v);
            }
        }
        Self::Text(s.to_string())
    }

    pub fn parse_f64_strict(s: &str) -> Option<f64> {
        if let Ok(v) = s.parse::<f64>() {
            if v.is_finite() {
                return Some(v);
            }
        }
        None
    }

    pub fn format_for_file(&self) -> String {
        match self {
            Self::Number(v) => format!("{v}"),
            Self::Text(s) => format_token(s),
        }
    }
}

impl PartialEq for Value {
    fn eq(&self, other: &Self) -> bool {
        match (self, other) {
            (Self::Number(a), Self::Number(b)) => (a - b).abs() < EPS,
            (Self::Text(a), Self::Text(b)) => a == b,
            _ => false,
        }
    }
}

impl PartialOrd for Value {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        match (self, other) {
            (Self::Number(a), Self::Number(b)) => a.partial_cmp(b),
            (Self::Text(a), Self::Text(b)) => Some(a.cmp(b)),
            (Self::Number(_), Self::Text(_)) => Some(Ordering::Less),
            (Self::Text(_), Self::Number(_)) => Some(Ordering::Greater),
        }
    }
}

impl fmt::Display for Value {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::Number(v) => write!(f, "{v}"),
            Self::Text(s) => write!(f, "{s}"),
        }
    }
}

pub fn tokenize(s: &str) -> Vec<String> {
    let mut tokens = Vec::new();
    let mut current = String::new();
    let mut in_token = false;
    let mut in_quotes = false;
    let mut quote_char = '\0';

    let mut chars = s.chars();
    while let Some(c) = chars.next() {
        if in_quotes {
            if c == '\\' {
                if let Some(next_c) = chars.next() {
                    current.push(next_c);
                }
            } else if c == quote_char {
                in_quotes = false;
            } else {
                current.push(c);
            }
        } else if c.is_whitespace() {
            if in_token {
                tokens.push(current.clone());
                current.clear();
                in_token = false;
            }
        } else if c == '"' || c == '\'' {
            in_quotes = true;
            quote_char = c;
            in_token = true;
        } else {
            current.push(c);
            in_token = true;
        }
    }
    if in_token {
        tokens.push(current);
    }
    tokens
}

pub fn format_token(s: &str) -> String {
    let need_quotes = s.is_empty()
        || s.chars()
            .any(|c| c.is_whitespace() || c == '"' || c == '\'' || c == '\\');
    if !need_quotes {
        return s.to_string();
    }
    let mut res = String::from("\"");
    for c in s.chars() {
        if c == '"' || c == '\\' {
            res.push('\\');
        }
        res.push(c);
    }
    res.push('"');
    res
}
