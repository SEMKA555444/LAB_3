use data_structures::test_runner::run_all_console_tests;
use data_structures::{
    CompleteBinaryTree, DoubleHashTable, DoubleList, ForwardList, LinearTable, MyArray, MyQueue,
    MyStack,
};
use std::collections::HashMap;
use std::env;
use std::process::ExitCode;

#[derive(Default)]
struct Storage {
    arrays: HashMap<String, MyArray>,
    flists: HashMap<String, ForwardList>,
    dlists: HashMap<String, DoubleList>,
    stacks: HashMap<String, MyStack>,
    queues: HashMap<String, MyQueue>,
    trees: HashMap<String, CompleteBinaryTree>,
    linears: HashMap<String, LinearTable>,
    doubles: HashMap<String, DoubleHashTable>,
}

fn path_for(base: &str, tag: &str, name: &str) -> String {
    format!("{base}.{tag}.{name}")
}

fn run_query(st: &mut Storage, query: &str, base: &str, bin: bool) {
    let tok: Vec<&str> = query.split_whitespace().collect();
    if tok.len() < 2 {
        println!("INVALID_QUERY");
        return;
    }
    let cmd = tok[0];
    let name = tok[1];

    match cmd {
        "APUSH" if tok.len() >= 3 => {
            let p = path_for(base, "array", name);
            let obj = st.arrays.entry(name.to_string()).or_insert_with(|| {
                let mut x = MyArray::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            obj.push_back(tok[2].to_string());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "AGET" if tok.len() >= 3 => {
            let p = path_for(base, "array", name);
            let obj = st.arrays.entry(name.to_string()).or_insert_with(|| {
                let mut x = MyArray::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            if let Ok(idx) = tok[2].parse::<usize>() {
                println!("{}", obj.get(idx));
            } else {
                println!("INVALID_INDEX");
            }
        }
        "FPUSH_BACK" if tok.len() >= 3 => {
            let p = path_for(base, "flist", name);
            let obj = st.flists.entry(name.to_string()).or_insert_with(|| {
                let mut x = ForwardList::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            obj.push_back(tok[2].to_string());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "LPUSH_BACK" if tok.len() >= 3 => {
            let p = path_for(base, "dlist", name);
            let obj = st.dlists.entry(name.to_string()).or_insert_with(|| {
                let mut x = DoubleList::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            obj.push_back(tok[2].to_string());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "SPUSH" if tok.len() >= 3 => {
            let p = path_for(base, "stack", name);
            let obj = st.stacks.entry(name.to_string()).or_insert_with(|| {
                let mut x = MyStack::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            obj.push(tok[2].to_string());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "SPOP" => {
            let p = path_for(base, "stack", name);
            let obj = st.stacks.entry(name.to_string()).or_insert_with(|| {
                let mut x = MyStack::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            println!("{}", obj.pop());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "QPUSH" if tok.len() >= 3 => {
            let p = path_for(base, "queue", name);
            let obj = st.queues.entry(name.to_string()).or_insert_with(|| {
                let mut x = MyQueue::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            obj.push(tok[2].to_string());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "QPOP" => {
            let p = path_for(base, "queue", name);
            let obj = st.queues.entry(name.to_string()).or_insert_with(|| {
                let mut x = MyQueue::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            println!("{}", obj.pop());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "TINSERT" if tok.len() >= 3 => {
            let p = path_for(base, "tree", name);
            let obj = st.trees.entry(name.to_string()).or_insert_with(|| {
                let mut x = CompleteBinaryTree::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            obj.insert(tok[2].to_string());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "TFIND" if tok.len() >= 3 => {
            let p = path_for(base, "tree", name);
            let obj = st.trees.entry(name.to_string()).or_insert_with(|| {
                let mut x = CompleteBinaryTree::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            println!("{}", if obj.find(tok[2]) { "TRUE" } else { "FALSE" });
        }
        "TDEL" if tok.len() >= 3 => {
            let p = path_for(base, "tree", name);
            let obj = st.trees.entry(name.to_string()).or_insert_with(|| {
                let mut x = CompleteBinaryTree::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            println!("{}", if obj.remove(tok[2]) { "TRUE" } else { "FALSE" });
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "HLP_PUT" if tok.len() >= 4 => {
            let p = path_for(base, "linear", name);
            let obj = st.linears.entry(name.to_string()).or_insert_with(|| {
                let mut x = LinearTable::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            obj.insert(tok[2].to_string(), tok[3].to_string());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "HLP_GET" if tok.len() >= 3 => {
            let p = path_for(base, "linear", name);
            let obj = st.linears.entry(name.to_string()).or_insert_with(|| {
                let mut x = LinearTable::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            println!("{}", obj.get(tok[2]));
        }
        "HDH_PUT" if tok.len() >= 4 => {
            let p = path_for(base, "doublehash", name);
            let obj = st.doubles.entry(name.to_string()).or_insert_with(|| {
                let mut x = DoubleHashTable::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            obj.insert(tok[2].to_string(), tok[3].to_string());
            if !base.is_empty() {
                if bin {
                    obj.save_binary(&p);
                } else {
                    obj.save_to_file(&p);
                }
            }
        }
        "HDH_GET" if tok.len() >= 3 => {
            let p = path_for(base, "doublehash", name);
            let obj = st.doubles.entry(name.to_string()).or_insert_with(|| {
                let mut x = DoubleHashTable::new();
                if !base.is_empty() {
                    if bin {
                        x.load_binary(&p);
                    } else {
                        x.load_from_file(&p);
                    }
                }
                x
            });
            println!("{}", obj.get(tok[2]));
        }
        _ => println!("UNKNOWN_COMMAND"),
    }
}

fn main() -> ExitCode {
    let args: Vec<String> = env::args().collect();
    if args.iter().any(|a| a == "--test") {
        return if run_all_console_tests() {
            ExitCode::SUCCESS
        } else {
            ExitCode::FAILURE
        };
    }

    let mut file_path = String::new();
    let mut query = String::new();
    let mut is_binary = false;
    let mut i = 1;
    while i < args.len() {
        match args[i].as_str() {
            "--file" if i + 1 < args.len() => {
                i += 1;
                file_path = args[i].clone();
            }
            "--query" if i + 1 < args.len() => {
                i += 1;
                query = args[i].clone();
            }
            "--format" if i + 1 < args.len() => {
                i += 1;
                is_binary = args[i] == "binary";
            }
            _ => {}
        }
        i += 1;
    }

    if query.is_empty() {
        println!(
            "Usage: lab3_rust --test | --file <base> [--format text|binary] --query \"<CMD> ...\""
        );
        return ExitCode::FAILURE;
    }

    let mut storage = Storage::default();
    run_query(&mut storage, &query, &file_path, is_binary);
    ExitCode::SUCCESS
}
