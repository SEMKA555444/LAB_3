use std::fs::File;
use std::io::{BufRead, BufReader, Read, Write};

pub fn write_text_items<'a, I>(file_name: &str, marker: &str, items: I) -> bool
where
    I: IntoIterator<Item = &'a str>,
{
    let Ok(mut f) = File::create(file_name) else {
        return false;
    };
    if writeln!(f, "{marker}").is_err() {
        return false;
    }
    for item in items {
        if writeln!(f, "{item}").is_err() {
            return false;
        }
    }
    true
}

pub fn read_text_items(file_name: &str, marker: &str) -> Option<Vec<String>> {
    let file = File::open(file_name).ok()?;
    let mut reader = BufReader::new(file);
    let mut header = String::new();
    reader.read_line(&mut header).ok()?;
    if header.trim_end_matches(['\r', '\n']) != marker {
        return None;
    }
    let mut out = Vec::new();
    for line in reader.lines() {
        out.push(line.ok()?);
    }
    Some(out)
}

pub fn write_binary_items<'a, I>(file_name: &str, marker: u8, items: I) -> bool
where
    I: IntoIterator<Item = &'a str>,
{
    let collected: Vec<&str> = items.into_iter().collect();
    let Ok(mut f) = File::create(file_name) else {
        return false;
    };
    if f.write_all(&[marker]).is_err() {
        return false;
    }
    let Ok(count) = u32::try_from(collected.len()) else {
        return false;
    };
    if f.write_all(&count.to_le_bytes()).is_err() {
        return false;
    }
    for item in collected {
        let Ok(len) = u32::try_from(item.len()) else {
            return false;
        };
        if f.write_all(&len.to_le_bytes()).is_err() {
            return false;
        }
        if f.write_all(item.as_bytes()).is_err() {
            return false;
        }
    }
    true
}

pub fn read_binary_items(file_name: &str, marker: u8) -> Option<Vec<String>> {
    let mut f = File::open(file_name).ok()?;
    let mut tag = [0u8; 1];
    f.read_exact(&mut tag).ok()?;
    if tag[0] != marker {
        return None;
    }
    let mut count_bytes = [0u8; 4];
    f.read_exact(&mut count_bytes).ok()?;
    let count = u32::from_le_bytes(count_bytes) as usize;
    let mut out = Vec::with_capacity(count.min(1024));
    for _ in 0..count {
        out.push(read_len_string(&mut f)?);
    }
    Some(out)
}

pub fn write_text_pairs<'a, I>(file_name: &str, marker: &str, pairs: I) -> bool
where
    I: IntoIterator<Item = (&'a str, &'a str)>,
{
    let Ok(mut f) = File::create(file_name) else {
        return false;
    };
    if writeln!(f, "{marker}").is_err() {
        return false;
    }
    for (k, v) in pairs {
        if writeln!(f, "{k}").is_err() || writeln!(f, "{v}").is_err() {
            return false;
        }
    }
    true
}

pub fn read_text_pairs(file_name: &str, marker: &str) -> Option<Vec<(String, String)>> {
    let items = read_text_items(file_name, marker)?;
    if items.len() % 2 != 0 {
        return None;
    }
    let mut out = Vec::with_capacity(items.len() / 2);
    let mut iter = items.into_iter();
    while let (Some(k), Some(v)) = (iter.next(), iter.next()) {
        out.push((k, v));
    }
    Some(out)
}

pub fn write_binary_pairs<'a, I>(file_name: &str, marker: u8, pairs: I) -> bool
where
    I: IntoIterator<Item = (&'a str, &'a str)>,
{
    let collected: Vec<(&str, &str)> = pairs.into_iter().collect();
    let Ok(mut f) = File::create(file_name) else {
        return false;
    };
    if f.write_all(&[marker]).is_err() {
        return false;
    }
    let Ok(count) = u32::try_from(collected.len()) else {
        return false;
    };
    if f.write_all(&count.to_le_bytes()).is_err() {
        return false;
    }
    for (k, v) in collected {
        if !write_len_string(&mut f, k) || !write_len_string(&mut f, v) {
            return false;
        }
    }
    true
}

pub fn read_binary_pairs(file_name: &str, marker: u8) -> Option<Vec<(String, String)>> {
    let mut f = File::open(file_name).ok()?;
    let mut tag = [0u8; 1];
    f.read_exact(&mut tag).ok()?;
    if tag[0] != marker {
        return None;
    }
    let mut count_bytes = [0u8; 4];
    f.read_exact(&mut count_bytes).ok()?;
    let count = u32::from_le_bytes(count_bytes) as usize;
    let mut out = Vec::with_capacity(count.min(1024));
    for _ in 0..count {
        let k = read_len_string(&mut f)?;
        let v = read_len_string(&mut f)?;
        out.push((k, v));
    }
    Some(out)
}

fn write_len_string(f: &mut File, s: &str) -> bool {
    let Ok(len) = u32::try_from(s.len()) else {
        return false;
    };
    f.write_all(&len.to_le_bytes()).is_ok() && f.write_all(s.as_bytes()).is_ok()
}

fn read_len_string(f: &mut File) -> Option<String> {
    let mut len_bytes = [0u8; 4];
    f.read_exact(&mut len_bytes).ok()?;
    let len = u32::from_le_bytes(len_bytes) as usize;
    let mut buf = vec![0u8; len];
    if len > 0 {
        f.read_exact(&mut buf).ok()?;
    }
    String::from_utf8(buf).ok()
}
