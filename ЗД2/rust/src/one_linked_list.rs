use std::fmt::Display;

#[derive(Debug, Clone, PartialEq)]
struct Node<T> {
    data: T,
    next: Option<Box<Node<T>>>,
}

#[derive(Debug, Clone, PartialEq)]
pub struct OneLinkedList<T> {
    head: Option<Box<Node<T>>>,
    len: usize,
}

impl<T> Default for OneLinkedList<T> {
    fn default() -> Self {
        Self::new()
    }
}

impl<T> OneLinkedList<T> {
    pub fn new() -> Self {
        Self { head: None, len: 0 }
    }

    pub fn push_front(&mut self, val: T) {
        let new_node = Box::new(Node {
            data: val,
            next: self.head.take(),
        });
        self.head = Some(new_node);
        self.len += 1;
    }

    pub fn push_back(&mut self, val: T) {
        let new_node = Box::new(Node {
            data: val,
            next: None,
        });
        if let Some(mut curr) = self.head.as_mut() {
            while curr.next.is_some() {
                curr = curr.next.as_mut().expect("next exists");
            }
            curr.next = Some(new_node);
        } else {
            self.head = Some(new_node);
        }
        self.len += 1;
    }

    pub fn pop_front(&mut self) -> Option<T> {
        self.head.take().map(|node| {
            self.head = node.next;
            self.len -= 1;
            node.data
        })
    }

    pub fn pop_back(&mut self) -> Option<T> {
        self.head.as_ref()?;
        if self.head.as_ref().is_some_and(|n| n.next.is_none()) {
            return self.pop_front();
        }
        let mut curr = self.head.as_mut()?;
        while curr.next.as_ref().is_some_and(|n| n.next.is_some()) {
            curr = curr.next.as_mut().expect("next exists");
        }
        self.len -= 1;
        curr.next.take().map(|n| n.data)
    }

    pub fn get_at(&self, index: usize) -> Option<&T> {
        let mut curr = self.head.as_ref();
        let mut i = 0;
        while let Some(node) = curr {
            if i == index {
                return Some(&node.data);
            }
            curr = node.next.as_ref();
            i += 1;
        }
        None
    }

    pub fn len(&self) -> usize {
        self.len
    }

    pub fn is_empty(&self) -> bool {
        self.len == 0
    }

    pub fn clear(&mut self) {
        while self.pop_front().is_some() {}
    }
}

impl<T: PartialEq> OneLinkedList<T> {
    pub fn insert_before(&mut self, target_val: &T, val: T) -> bool {
        if self.head.is_none() {
            return false;
        }
        if self.head.as_ref().is_some_and(|h| &h.data == target_val) {
            self.push_front(val);
            return true;
        }
        let mut curr = match self.head.as_mut() {
            Some(h) => h,
            None => return false,
        };
        while curr.next.is_some() {
            if curr.next.as_ref().is_some_and(|n| &n.data == target_val) {
                let new_node = Box::new(Node {
                    data: val,
                    next: curr.next.take(),
                });
                curr.next = Some(new_node);
                self.len += 1;
                return true;
            }
            curr = curr.next.as_mut().expect("next exists");
        }
        false
    }

    pub fn insert_after(&mut self, target_val: &T, val: T) -> bool {
        let mut curr = self.head.as_mut();
        while let Some(node) = curr {
            if &node.data == target_val {
                let new_node = Box::new(Node {
                    data: val,
                    next: node.next.take(),
                });
                node.next = Some(new_node);
                self.len += 1;
                return true;
            }
            curr = node.next.as_mut();
        }
        false
    }

    pub fn remove_before(&mut self, target_val: &T) -> bool {
        if self.head.is_none() || self.head.as_ref().is_some_and(|h| h.next.is_none()) {
            return false;
        }
        if self.head.as_ref().is_some_and(|h| &h.data == target_val) {
            return false;
        }
        if self
            .head
            .as_ref()
            .and_then(|h| h.next.as_ref())
            .is_some_and(|n| &n.data == target_val)
        {
            return self.pop_front().is_some();
        }
        let mut curr = match self.head.as_mut() {
            Some(h) => h,
            None => return false,
        };
        while curr.next.as_ref().and_then(|n| n.next.as_ref()).is_some() {
            let matches = curr
                .next
                .as_ref()
                .and_then(|n| n.next.as_ref())
                .is_some_and(|nn| &nn.data == target_val);
            if matches {
                if let Some(mut to_del) = curr.next.take() {
                    curr.next = to_del.next.take();
                    self.len -= 1;
                    return true;
                }
            }
            curr = curr.next.as_mut().expect("next exists");
        }
        false
    }

    pub fn remove_after(&mut self, target_val: &T) -> bool {
        let mut curr = self.head.as_mut();
        while let Some(node) = curr {
            if &node.data == target_val {
                if let Some(mut to_del) = node.next.take() {
                    node.next = to_del.next.take();
                    self.len -= 1;
                    return true;
                }
                return false;
            }
            curr = node.next.as_mut();
        }
        false
    }

    pub fn remove_by_value(&mut self, val: &T) -> usize {
        let mut removed = 0;
        while self.head.as_ref().is_some_and(|h| &h.data == val) {
            self.pop_front();
            removed += 1;
        }
        let mut curr = match self.head.as_mut() {
            Some(h) => h,
            None => return removed,
        };
        while curr.next.is_some() {
            if curr.next.as_ref().is_some_and(|n| &n.data == val) {
                if let Some(mut to_del) = curr.next.take() {
                    curr.next = to_del.next.take();
                    self.len -= 1;
                    removed += 1;
                }
            } else {
                curr = curr.next.as_mut().expect("next exists");
            }
        }
        removed
    }

    pub fn search_by_value(&self, val: &T) -> Option<usize> {
        let mut curr = self.head.as_ref();
        let mut idx = 0;
        while let Some(node) = curr {
            if &node.data == val {
                return Some(idx);
            }
            curr = node.next.as_ref();
            idx += 1;
        }
        None
    }
}

impl<T: Clone> OneLinkedList<T> {
    pub fn to_vec(&self) -> Vec<T> {
        let mut res = Vec::with_capacity(self.len);
        let mut curr = self.head.as_ref();
        while let Some(node) = curr {
            res.push(node.data.clone());
            curr = node.next.as_ref();
        }
        res
    }
}

impl<T: Display + Clone> OneLinkedList<T> {
    pub fn print(&self) {
        let mut curr = self.head.as_ref();
        let mut idx = 0;
        while let Some(node) = curr {
            println!("{idx} : {}", node.data);
            curr = node.next.as_ref();
            idx += 1;
        }
    }

    pub fn print_reverse(&self) {
        let vals = self.to_vec();
        for i in (0..vals.len()).rev() {
            println!("{i} : {}", vals[i]);
        }
    }
}

impl<T: Display + Clone + Ord> OneLinkedList<T> {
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
