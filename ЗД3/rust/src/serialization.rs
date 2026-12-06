use std::fs::File;
use std::io::{self, BufRead, BufReader, BufWriter, ErrorKind, Read, Write};

use crate::array::Array;
use crate::complete_binary_tree::CompleteBinaryTree;
use crate::database::Database;
use crate::doubly_linked_list::DoublyLinkedList;
use crate::hash_table::{CollisionMode, HashTable};
use crate::one_linked_list::OneLinkedList;
use crate::queue::Queue;
use crate::stack::Stack;
use crate::value::Value;

pub struct BinarySerializer;
pub struct TextSerializer;

fn io_err(msg: &str) -> io::Error {
    io::Error::new(ErrorKind::InvalidData, msg)
}

impl BinarySerializer {
    fn write_u8<W: Write>(w: &mut W, v: u8) -> io::Result<()> {
        w.write_all(&[v])
    }

    fn write_u32<W: Write>(w: &mut W, v: u32) -> io::Result<()> {
        w.write_all(&v.to_le_bytes())
    }

    fn write_f64<W: Write>(w: &mut W, v: f64) -> io::Result<()> {
        w.write_all(&v.to_le_bytes())
    }

    fn write_string<W: Write>(w: &mut W, s: &str) -> io::Result<()> {
        let len = u32::try_from(s.len()).map_err(|_| io_err("string too long"))?;
        Self::write_u32(w, len)?;
        w.write_all(s.as_bytes())
    }

    fn write_value<W: Write>(w: &mut W, v: &Value) -> io::Result<()> {
        match v {
            Value::Number(n) => {
                Self::write_u8(w, 0)?;
                Self::write_f64(w, *n)
            }
            Value::Text(s) => {
                Self::write_u8(w, 1)?;
                Self::write_string(w, s)
            }
        }
    }

    fn read_u8<R: Read>(r: &mut R) -> io::Result<u8> {
        let mut buf = [0u8; 1];
        r.read_exact(&mut buf)?;
        Ok(buf[0])
    }

    fn read_u32<R: Read>(r: &mut R) -> io::Result<u32> {
        let mut buf = [0u8; 4];
        r.read_exact(&mut buf)?;
        Ok(u32::from_le_bytes(buf))
    }

    fn read_f64<R: Read>(r: &mut R) -> io::Result<f64> {
        let mut buf = [0u8; 8];
        r.read_exact(&mut buf)?;
        Ok(f64::from_le_bytes(buf))
    }

    fn read_string<R: Read>(r: &mut R) -> io::Result<String> {
        let len = Self::read_u32(r)? as usize;
        let mut buf = vec![0u8; len];
        r.read_exact(&mut buf)?;
        String::from_utf8(buf).map_err(|_| io_err("invalid UTF-8"))
    }

    fn read_value<R: Read>(r: &mut R) -> io::Result<Value> {
        match Self::read_u8(r)? {
            0 => Ok(Value::Number(Self::read_f64(r)?)),
            1 => Ok(Value::Text(Self::read_string(r)?)),
            _ => Err(io_err("invalid value tag")),
        }
    }

    pub fn serialize_array<W: Write>(w: &mut W, arr: &Array<Value>) -> io::Result<()> {
        Self::write_u32(w, arr.len() as u32)?;
        for v in arr.as_slice() {
            Self::write_value(w, v)?;
        }
        Ok(())
    }

    pub fn deserialize_array<R: Read>(r: &mut R) -> io::Result<Array<Value>> {
        let len = Self::read_u32(r)? as usize;
        let mut arr = Array::with_capacity(len);
        for _ in 0..len {
            arr.push_back(Self::read_value(r)?);
        }
        Ok(arr)
    }

    pub fn serialize_one_linked_list<W: Write>(
        w: &mut W,
        list: &OneLinkedList<Value>,
    ) -> io::Result<()> {
        let items = list.to_vec();
        Self::write_u32(w, items.len() as u32)?;
        for v in &items {
            Self::write_value(w, v)?;
        }
        Ok(())
    }

    pub fn deserialize_one_linked_list<R: Read>(r: &mut R) -> io::Result<OneLinkedList<Value>> {
        let len = Self::read_u32(r)? as usize;
        let mut list = OneLinkedList::new();
        for _ in 0..len {
            list.push_back(Self::read_value(r)?);
        }
        Ok(list)
    }

    pub fn serialize_doubly_linked_list<W: Write>(
        w: &mut W,
        list: &DoublyLinkedList<Value>,
    ) -> io::Result<()> {
        let items = list.to_vec();
        Self::write_u32(w, items.len() as u32)?;
        for v in &items {
            Self::write_value(w, v)?;
        }
        Ok(())
    }

    pub fn deserialize_doubly_linked_list<R: Read>(
        r: &mut R,
    ) -> io::Result<DoublyLinkedList<Value>> {
        let len = Self::read_u32(r)? as usize;
        let mut list = DoublyLinkedList::new();
        for _ in 0..len {
            list.push_back(Self::read_value(r)?);
        }
        Ok(list)
    }

    pub fn serialize_stack<W: Write>(w: &mut W, st: &Stack<Value>) -> io::Result<()> {
        let items = st.to_vec_bottom_to_top();
        Self::write_u32(w, items.len() as u32)?;
        for v in &items {
            Self::write_value(w, v)?;
        }
        Ok(())
    }

    pub fn deserialize_stack<R: Read>(r: &mut R) -> io::Result<Stack<Value>> {
        let len = Self::read_u32(r)? as usize;
        let mut st = Stack::new();
        for _ in 0..len {
            st.push(Self::read_value(r)?);
        }
        Ok(st)
    }

    pub fn serialize_queue<W: Write>(w: &mut W, q: &Queue<Value>) -> io::Result<()> {
        let items = q.to_vec();
        Self::write_u32(w, items.len() as u32)?;
        for v in &items {
            Self::write_value(w, v)?;
        }
        Ok(())
    }

    pub fn deserialize_queue<R: Read>(r: &mut R) -> io::Result<Queue<Value>> {
        let len = Self::read_u32(r)? as usize;
        let mut q = Queue::new();
        for _ in 0..len {
            q.push(Self::read_value(r)?);
        }
        Ok(q)
    }

    pub fn serialize_hash_table<W: Write>(
        w: &mut W,
        ht: &HashTable<String, Value>,
    ) -> io::Result<()> {
        let mode_byte = match ht.collision_mode() {
            CollisionMode::LinearProbing => 0u8,
            CollisionMode::DoubleHashing => 1u8,
        };
        Self::write_u8(w, mode_byte)?;
        Self::write_u32(w, ht.capacity() as u32)?;
        let entries = ht.entries();
        Self::write_u32(w, entries.len() as u32)?;
        for (k, v) in &entries {
            Self::write_string(w, k)?;
            Self::write_value(w, v)?;
        }
        Ok(())
    }

    pub fn deserialize_hash_table<R: Read>(r: &mut R) -> io::Result<HashTable<String, Value>> {
        let mode_byte = Self::read_u8(r)?;
        let cap = Self::read_u32(r)? as usize;
        let count = Self::read_u32(r)? as usize;
        let mode = if mode_byte == 0 {
            CollisionMode::LinearProbing
        } else {
            CollisionMode::DoubleHashing
        };
        let mut ht = HashTable::new(cap.max(17), mode);
        for _ in 0..count {
            let k = Self::read_string(r)?;
            let v = Self::read_value(r)?;
            ht.insert(k, v);
        }
        Ok(ht)
    }

    pub fn serialize_tree<W: Write>(w: &mut W, tree: &CompleteBinaryTree) -> io::Result<()> {
        let items = tree.to_bfs_vec();
        Self::write_u32(w, items.len() as u32)?;
        for d in items {
            Self::write_f64(w, d)?;
        }
        Ok(())
    }

    pub fn deserialize_tree<R: Read>(r: &mut R) -> io::Result<CompleteBinaryTree> {
        let count = Self::read_u32(r)? as usize;
        let mut tree = CompleteBinaryTree::new();
        for _ in 0..count {
            tree.insert(Self::read_f64(r)?);
        }
        Ok(tree)
    }

    pub fn save_database(db: &Database, filename: &str) -> io::Result<()> {
        let file = File::create(filename)?;
        let mut w = BufWriter::new(file);
        w.write_all(b"LR3B")?;
        Self::write_u8(&mut w, 1)?;

        Self::write_u32(&mut w, db.arrays().len() as u32)?;
        for (name, arr) in db.arrays() {
            Self::write_string(&mut w, name)?;
            Self::serialize_array(&mut w, arr)?;
        }

        Self::write_u32(&mut w, db.single_lists().len() as u32)?;
        for (name, list) in db.single_lists() {
            Self::write_string(&mut w, name)?;
            Self::serialize_one_linked_list(&mut w, list)?;
        }

        Self::write_u32(&mut w, db.double_lists().len() as u32)?;
        for (name, list) in db.double_lists() {
            Self::write_string(&mut w, name)?;
            Self::serialize_doubly_linked_list(&mut w, list)?;
        }

        Self::write_u32(&mut w, db.stacks().len() as u32)?;
        for (name, st) in db.stacks() {
            Self::write_string(&mut w, name)?;
            Self::serialize_stack(&mut w, st)?;
        }

        Self::write_u32(&mut w, db.queues().len() as u32)?;
        for (name, q) in db.queues() {
            Self::write_string(&mut w, name)?;
            Self::serialize_queue(&mut w, q)?;
        }

        Self::write_u32(&mut w, db.hash_tables().len() as u32)?;
        for (name, ht) in db.hash_tables() {
            Self::write_string(&mut w, name)?;
            Self::serialize_hash_table(&mut w, ht)?;
        }

        Self::write_u32(&mut w, db.trees().len() as u32)?;
        for (name, tree) in db.trees() {
            Self::write_string(&mut w, name)?;
            Self::serialize_tree(&mut w, tree)?;
        }

        w.flush()
    }

    pub fn load_database(db: &mut Database, filename: &str) -> io::Result<()> {
        let file = File::open(filename)?;
        let mut r = BufReader::new(file);

        let mut magic = [0u8; 4];
        r.read_exact(&mut magic)?;
        if &magic != b"LR3B" {
            return Err(io_err("invalid LR3B magic header"));
        }
        let version = Self::read_u8(&mut r)?;
        if version != 1 {
            return Err(io_err("unsupported LR3B version"));
        }

        db.clear_all();

        let cnt = Self::read_u32(&mut r)? as usize;
        for _ in 0..cnt {
            let name = Self::read_string(&mut r)?;
            let val = Self::deserialize_array(&mut r)?;
            db.arrays_mut().insert(name, val);
        }

        let cnt = Self::read_u32(&mut r)? as usize;
        for _ in 0..cnt {
            let name = Self::read_string(&mut r)?;
            let val = Self::deserialize_one_linked_list(&mut r)?;
            db.single_lists_mut().insert(name, val);
        }

        let cnt = Self::read_u32(&mut r)? as usize;
        for _ in 0..cnt {
            let name = Self::read_string(&mut r)?;
            let val = Self::deserialize_doubly_linked_list(&mut r)?;
            db.double_lists_mut().insert(name, val);
        }

        let cnt = Self::read_u32(&mut r)? as usize;
        for _ in 0..cnt {
            let name = Self::read_string(&mut r)?;
            let val = Self::deserialize_stack(&mut r)?;
            db.stacks_mut().insert(name, val);
        }

        let cnt = Self::read_u32(&mut r)? as usize;
        for _ in 0..cnt {
            let name = Self::read_string(&mut r)?;
            let val = Self::deserialize_queue(&mut r)?;
            db.queues_mut().insert(name, val);
        }

        let cnt = Self::read_u32(&mut r)? as usize;
        for _ in 0..cnt {
            let name = Self::read_string(&mut r)?;
            let val = Self::deserialize_hash_table(&mut r)?;
            db.hash_tables_mut().insert(name, val);
        }

        let cnt = Self::read_u32(&mut r)? as usize;
        for _ in 0..cnt {
            let name = Self::read_string(&mut r)?;
            let val = Self::deserialize_tree(&mut r)?;
            db.trees_mut().insert(name, val);
        }

        Ok(())
    }
}

impl TextSerializer {
    fn escape_string(s: &str) -> String {
        let mut out = String::from("\"");
        for c in s.chars() {
            match c {
                '\\' => out.push_str("\\\\"),
                '"' => out.push_str("\\\""),
                '\n' => out.push_str("\\n"),
                '\r' => out.push_str("\\r"),
                '\t' => out.push_str("\\t"),
                _ => out.push(c),
            }
        }
        out.push('"');
        out
    }

    fn format_typed_value(v: &Value) -> String {
        match v {
            Value::Number(n) => format!("N:{n}"),
            Value::Text(s) => format!("S:{}", Self::escape_string(s)),
        }
    }

    fn parse_quoted_string(token: &str) -> io::Result<String> {
        let bytes = token.as_bytes();
        if bytes.len() < 2 || bytes[0] != b'"' || bytes[bytes.len() - 1] != b'"' {
            return Err(io_err("expected quoted string"));
        }
        let inner = &token[1..token.len() - 1];
        let mut out = String::new();
        let mut chars = inner.chars();
        while let Some(c) = chars.next() {
            if c == '\\' {
                let esc = chars.next().ok_or_else(|| io_err("dangling escape"))?;
                match esc {
                    '\\' => out.push('\\'),
                    '"' => out.push('"'),
                    'n' => out.push('\n'),
                    'r' => out.push('\r'),
                    't' => out.push('\t'),
                    other => out.push(other),
                }
            } else {
                out.push(c);
            }
        }
        Ok(out)
    }

    fn parse_typed_value(token: &str) -> io::Result<Value> {
        if let Some(rest) = token.strip_prefix("N:") {
            let num = Value::parse_f64_strict(rest).ok_or_else(|| io_err("invalid number"))?;
            return Ok(Value::Number(num));
        }
        if let Some(rest) = token.strip_prefix("S:") {
            return Ok(Value::Text(Self::parse_quoted_string(rest)?));
        }
        Err(io_err("invalid typed token"))
    }

    fn split_tokens(line: &str) -> Vec<String> {
        let mut tokens = Vec::new();
        let mut cur = String::new();
        let mut in_token = false;
        let mut in_quotes = false;
        let mut chars = line.chars();

        while let Some(c) = chars.next() {
            if in_quotes {
                cur.push(c);
                if c == '\\' {
                    if let Some(next_c) = chars.next() {
                        cur.push(next_c);
                    }
                } else if c == '"' {
                    in_quotes = false;
                }
            } else if c.is_whitespace() {
                if in_token {
                    tokens.push(cur.clone());
                    cur.clear();
                    in_token = false;
                }
            } else {
                if c == '"' {
                    in_quotes = true;
                }
                cur.push(c);
                in_token = true;
            }
        }
        if in_token {
            tokens.push(cur);
        }
        tokens
    }

    fn format_sequence(tag: &str, name: &str, items: &[Value]) -> String {
        let mut line = format!("{tag} {} {}", Self::escape_string(name), items.len());
        for v in items {
            line.push(' ');
            line.push_str(&Self::format_typed_value(v));
        }
        line
    }

    pub fn serialize_array(name: &str, arr: &Array<Value>) -> String {
        Self::format_sequence("M", name, arr.as_slice())
    }

    pub fn serialize_one_linked_list(name: &str, list: &OneLinkedList<Value>) -> String {
        Self::format_sequence("F", name, &list.to_vec())
    }

    pub fn serialize_doubly_linked_list(name: &str, list: &DoublyLinkedList<Value>) -> String {
        Self::format_sequence("L", name, &list.to_vec())
    }

    pub fn serialize_stack(name: &str, st: &Stack<Value>) -> String {
        Self::format_sequence("S", name, &st.to_vec_bottom_to_top())
    }

    pub fn serialize_queue(name: &str, q: &Queue<Value>) -> String {
        Self::format_sequence("Q", name, &q.to_vec())
    }

    pub fn serialize_hash_table(name: &str, ht: &HashTable<String, Value>) -> String {
        let mode = match ht.collision_mode() {
            CollisionMode::LinearProbing => "LP",
            CollisionMode::DoubleHashing => "DH",
        };
        let entries = ht.entries();
        let mut line = format!(
            "H {} {mode} {} {}",
            Self::escape_string(name),
            ht.capacity(),
            entries.len()
        );
        for (k, v) in &entries {
            line.push_str(" S:");
            line.push_str(&Self::escape_string(k));
            line.push(' ');
            line.push_str(&Self::format_typed_value(v));
        }
        line
    }

    pub fn serialize_tree(name: &str, tree: &CompleteBinaryTree) -> String {
        let items = tree.to_bfs_vec();
        let mut line = format!("T {} {}", Self::escape_string(name), items.len());
        for d in items {
            line.push(' ');
            line.push_str(&format!("{d}"));
        }
        line
    }

    pub fn save_database(db: &Database, filename: &str) -> io::Result<()> {
        let file = File::create(filename)?;
        let mut w = BufWriter::new(file);
        writeln!(w, "# LR3_TEXT v1")?;
        for (name, arr) in db.arrays() {
            writeln!(w, "{}", Self::serialize_array(name, arr))?;
        }
        for (name, list) in db.single_lists() {
            writeln!(w, "{}", Self::serialize_one_linked_list(name, list))?;
        }
        for (name, list) in db.double_lists() {
            writeln!(w, "{}", Self::serialize_doubly_linked_list(name, list))?;
        }
        for (name, st) in db.stacks() {
            writeln!(w, "{}", Self::serialize_stack(name, st))?;
        }
        for (name, q) in db.queues() {
            writeln!(w, "{}", Self::serialize_queue(name, q))?;
        }
        for (name, ht) in db.hash_tables() {
            writeln!(w, "{}", Self::serialize_hash_table(name, ht))?;
        }
        for (name, tree) in db.trees() {
            writeln!(w, "{}", Self::serialize_tree(name, tree))?;
        }
        w.flush()
    }

    pub fn load_database(db: &mut Database, filename: &str) -> io::Result<()> {
        let file = File::open(filename)?;
        let reader = BufReader::new(file);
        db.clear_all();

        for line_res in reader.lines() {
            let line = line_res?;
            if line.is_empty() || line.starts_with('#') {
                continue;
            }
            let tokens = Self::split_tokens(&line);
            if tokens.len() < 3 {
                return Err(io_err("malformed text record"));
            }
            let tag = tokens[0].as_str();
            let name = Self::parse_quoted_string(&tokens[1])?;

            match tag {
                "M" | "F" | "L" | "S" | "Q" => {
                    let count: usize = tokens[2]
                        .parse()
                        .map_err(|_| io_err("invalid element count"))?;
                    if tokens.len() != 3 + count {
                        return Err(io_err("element count mismatch"));
                    }
                    for tok in &tokens[3..] {
                        let val = Self::parse_typed_value(tok)?;
                        match tag {
                            "M" => db
                                .arrays_mut()
                                .entry(name.clone())
                                .or_default()
                                .push_back(val),
                            "F" => db
                                .single_lists_mut()
                                .entry(name.clone())
                                .or_default()
                                .push_back(val),
                            "L" => db
                                .double_lists_mut()
                                .entry(name.clone())
                                .or_default()
                                .push_back(val),
                            "S" => db.stacks_mut().entry(name.clone()).or_default().push(val),
                            _ => db.queues_mut().entry(name.clone()).or_default().push(val),
                        }
                    }
                    if count == 0 {
                        match tag {
                            "M" => {
                                db.arrays_mut().entry(name).or_default();
                            }
                            "F" => {
                                db.single_lists_mut().entry(name).or_default();
                            }
                            "L" => {
                                db.double_lists_mut().entry(name).or_default();
                            }
                            "S" => {
                                db.stacks_mut().entry(name).or_default();
                            }
                            _ => {
                                db.queues_mut().entry(name).or_default();
                            }
                        }
                    }
                }
                "H" => {
                    if tokens.len() < 5 {
                        return Err(io_err("malformed hash record"));
                    }
                    let mode = if tokens[2] == "LP" {
                        CollisionMode::LinearProbing
                    } else {
                        CollisionMode::DoubleHashing
                    };
                    let cap: usize = tokens[3].parse().map_err(|_| io_err("invalid capacity"))?;
                    let count: usize = tokens[4].parse().map_err(|_| io_err("invalid count"))?;
                    if tokens.len() != 5 + count * 2 {
                        return Err(io_err("hash entry count mismatch"));
                    }
                    let mut ht = HashTable::new(cap.max(17), mode);
                    for i in 0..count {
                        let key_tok = &tokens[5 + i * 2];
                        let raw_key = key_tok
                            .strip_prefix("S:")
                            .ok_or_else(|| io_err("expected S: key"))?;
                        let k = Self::parse_quoted_string(raw_key)?;
                        let v = Self::parse_typed_value(&tokens[6 + i * 2])?;
                        ht.insert(k, v);
                    }
                    db.hash_tables_mut().insert(name, ht);
                }
                "T" => {
                    let count: usize = tokens[2]
                        .parse()
                        .map_err(|_| io_err("invalid tree count"))?;
                    if tokens.len() != 3 + count {
                        return Err(io_err("tree element count mismatch"));
                    }
                    let tree = db.trees_mut().entry(name).or_default();
                    for tok in &tokens[3..] {
                        let d = Value::parse_f64_strict(tok)
                            .ok_or_else(|| io_err("invalid float in tree"))?;
                        tree.insert(d);
                    }
                }
                _ => return Err(io_err("unknown container tag")),
            }
        }

        Ok(())
    }
}
