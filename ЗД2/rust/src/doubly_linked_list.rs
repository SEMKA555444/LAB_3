use std::fmt::Display;

#[derive(Debug, Clone)]
struct DNode<T> {
    data: T,
    prev: Option<usize>,
    next: Option<usize>,
}

#[derive(Debug, Clone)]
pub struct DoublyLinkedList<T> {
    nodes: Vec<Option<DNode<T>>>,
    head: Option<usize>,
    tail: Option<usize>,
    len: usize,
    free_list: Vec<usize>,
}

impl<T> Default for DoublyLinkedList<T> {
    fn default() -> Self {
        Self::new()
    }
}

impl<T> DoublyLinkedList<T> {
    pub fn new() -> Self {
        Self {
            nodes: Vec::new(),
            head: None,
            tail: None,
            len: 0,
            free_list: Vec::new(),
        }
    }

    fn alloc_node(&mut self, data: T, prev: Option<usize>, next: Option<usize>) -> usize {
        let node = DNode { data, prev, next };
        if let Some(idx) = self.free_list.pop() {
            self.nodes[idx] = Some(node);
            idx
        } else {
            let idx = self.nodes.len();
            self.nodes.push(Some(node));
            idx
        }
    }

    fn free_node(&mut self, idx: usize) -> T {
        let node = self.nodes[idx].take().expect("invalid node index");
        self.free_list.push(idx);
        node.data
    }

    pub fn push_front(&mut self, val: T) {
        let new_idx = self.alloc_node(val, None, self.head);
        if let Some(old_head) = self.head {
            if let Some(ref mut node) = self.nodes[old_head] {
                node.prev = Some(new_idx);
            }
        } else {
            self.tail = Some(new_idx);
        }
        self.head = Some(new_idx);
        self.len += 1;
    }

    pub fn push_back(&mut self, val: T) {
        let new_idx = self.alloc_node(val, self.tail, None);
        if let Some(old_tail) = self.tail {
            if let Some(ref mut node) = self.nodes[old_tail] {
                node.next = Some(new_idx);
            }
        } else {
            self.head = Some(new_idx);
        }
        self.tail = Some(new_idx);
        self.len += 1;
    }

    pub fn pop_front(&mut self) -> Option<T> {
        let head_idx = self.head?;
        let next_idx = self.nodes[head_idx].as_ref()?.next;
        let val = self.free_node(head_idx);
        self.head = next_idx;
        if let Some(new_head) = self.head {
            if let Some(ref mut node) = self.nodes[new_head] {
                node.prev = None;
            }
        } else {
            self.tail = None;
        }
        self.len -= 1;
        Some(val)
    }

    pub fn pop_back(&mut self) -> Option<T> {
        let tail_idx = self.tail?;
        let prev_idx = self.nodes[tail_idx].as_ref()?.prev;
        let val = self.free_node(tail_idx);
        self.tail = prev_idx;
        if let Some(new_tail) = self.tail {
            if let Some(ref mut node) = self.nodes[new_tail] {
                node.next = None;
            }
        } else {
            self.head = None;
        }
        self.len -= 1;
        Some(val)
    }

    fn get_node_idx_at(&self, index: usize) -> Option<usize> {
        let mut curr = self.head;
        let mut i = 0;
        while let Some(idx) = curr {
            if i == index {
                return Some(idx);
            }
            curr = self.nodes[idx].as_ref()?.next;
            i += 1;
        }
        None
    }

    pub fn get_at(&self, index: usize) -> Option<&T> {
        let idx = self.get_node_idx_at(index)?;
        self.nodes[idx].as_ref().map(|n| &n.data)
    }

    pub fn len(&self) -> usize {
        self.len
    }

    pub fn is_empty(&self) -> bool {
        self.len == 0
    }

    pub fn clear(&mut self) {
        self.nodes.clear();
        self.head = None;
        self.tail = None;
        self.len = 0;
        self.free_list.clear();
    }

    fn remove_node(&mut self, idx: usize) -> T {
        let (prev_idx, next_idx) = {
            let node = self.nodes[idx].as_ref().expect("valid node");
            (node.prev, node.next)
        };
        if let Some(p) = prev_idx {
            if let Some(ref mut pnode) = self.nodes[p] {
                pnode.next = next_idx;
            }
        } else {
            self.head = next_idx;
        }
        if let Some(n) = next_idx {
            if let Some(ref mut nnode) = self.nodes[n] {
                nnode.prev = prev_idx;
            }
        } else {
            self.tail = prev_idx;
        }
        self.len -= 1;
        self.free_node(idx)
    }
}

impl<T: PartialEq> DoublyLinkedList<T> {
    fn find_node_idx(&self, val: &T) -> Option<usize> {
        let mut curr = self.head;
        while let Some(idx) = curr {
            if let Some(ref node) = self.nodes[idx] {
                if &node.data == val {
                    return Some(idx);
                }
                curr = node.next;
            } else {
                break;
            }
        }
        None
    }

    pub fn insert_before(&mut self, target_val: &T, val: T) -> bool {
        let target_idx = match self.find_node_idx(target_val) {
            Some(i) => i,
            None => return false,
        };
        let prev_idx = self.nodes[target_idx].as_ref().and_then(|n| n.prev);
        if prev_idx.is_none() {
            self.push_front(val);
            return true;
        }
        let new_idx = self.alloc_node(val, prev_idx, Some(target_idx));
        if let Some(p) = prev_idx {
            if let Some(ref mut pnode) = self.nodes[p] {
                pnode.next = Some(new_idx);
            }
        }
        if let Some(ref mut tnode) = self.nodes[target_idx] {
            tnode.prev = Some(new_idx);
        }
        self.len += 1;
        true
    }

    pub fn insert_after(&mut self, target_val: &T, val: T) -> bool {
        let target_idx = match self.find_node_idx(target_val) {
            Some(i) => i,
            None => return false,
        };
        let next_idx = self.nodes[target_idx].as_ref().and_then(|n| n.next);
        if next_idx.is_none() {
            self.push_back(val);
            return true;
        }
        let new_idx = self.alloc_node(val, Some(target_idx), next_idx);
        if let Some(n) = next_idx {
            if let Some(ref mut nnode) = self.nodes[n] {
                nnode.prev = Some(new_idx);
            }
        }
        if let Some(ref mut tnode) = self.nodes[target_idx] {
            tnode.next = Some(new_idx);
        }
        self.len += 1;
        true
    }

    pub fn remove_before(&mut self, target_val: &T) -> bool {
        let target_idx = match self.find_node_idx(target_val) {
            Some(i) => i,
            None => return false,
        };
        let prev_idx = match self.nodes[target_idx].as_ref().and_then(|n| n.prev) {
            Some(p) => p,
            None => return false,
        };
        self.remove_node(prev_idx);
        true
    }

    pub fn remove_after(&mut self, target_val: &T) -> bool {
        let target_idx = match self.find_node_idx(target_val) {
            Some(i) => i,
            None => return false,
        };
        let next_idx = match self.nodes[target_idx].as_ref().and_then(|n| n.next) {
            Some(n) => n,
            None => return false,
        };
        self.remove_node(next_idx);
        true
    }

    pub fn remove_by_value(&mut self, val: &T) -> usize {
        let mut removed = 0;
        let mut curr = self.head;
        while let Some(idx) = curr {
            let (matches, next_idx) = {
                let node = self.nodes[idx].as_ref().expect("valid node");
                (&node.data == val, node.next)
            };
            if matches {
                self.remove_node(idx);
                removed += 1;
            }
            curr = next_idx;
        }
        removed
    }

    pub fn search_by_value(&self, val: &T) -> Option<usize> {
        let mut curr = self.head;
        let mut i = 0;
        while let Some(idx) = curr {
            if let Some(ref node) = self.nodes[idx] {
                if &node.data == val {
                    return Some(i);
                }
                curr = node.next;
                i += 1;
            } else {
                break;
            }
        }
        None
    }
}

impl<T: Clone> DoublyLinkedList<T> {
    pub fn to_vec(&self) -> Vec<T> {
        let mut res = Vec::with_capacity(self.len);
        let mut curr = self.head;
        while let Some(idx) = curr {
            if let Some(ref node) = self.nodes[idx] {
                res.push(node.data.clone());
                curr = node.next;
            } else {
                break;
            }
        }
        res
    }
}

impl<T: Display + Clone> DoublyLinkedList<T> {
    pub fn print(&self) {
        for (i, v) in self.to_vec().iter().enumerate() {
            println!("{i} : {v}");
        }
    }

    pub fn print_reverse(&self) {
        let mut curr = self.tail;
        let mut idx = self.len;
        while let Some(node_idx) = curr {
            if let Some(ref node) = self.nodes[node_idx] {
                idx -= 1;
                println!("{idx} : {}", node.data);
                curr = node.prev;
            } else {
                break;
            }
        }
    }
}

impl<T: Display + Clone + Ord> DoublyLinkedList<T> {
    pub fn print_ascending(&self) {
        let mut vals = self.to_vec();
        vals.sort();
        for (i, v) in vals.iter().enumerate() {
            println!("{i} : {v}");
        }
    }

    pub fn print_descending(&self) {
        let mut vals = self.to_vec();
        vals.sort_by(|a, b| b.cmp(a));
        for (i, v) in vals.iter().enumerate() {
            println!("{i} : {v}");
        }
    }
}
