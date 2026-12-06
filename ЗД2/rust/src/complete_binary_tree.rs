use std::cell::RefCell;
use std::collections::VecDeque;
use std::rc::Rc;

const EPS: f64 = 1e-9;

struct TreeNode {
    data: f64,
    left: Option<Rc<RefCell<TreeNode>>>,
    right: Option<Rc<RefCell<TreeNode>>>,
}

impl TreeNode {
    fn new(data: f64) -> Rc<RefCell<Self>> {
        Rc::new(RefCell::new(Self {
            data,
            left: None,
            right: None,
        }))
    }
}

pub struct CompleteBinaryTree {
    root: Option<Rc<RefCell<TreeNode>>>,
    size: usize,
}

impl Default for CompleteBinaryTree {
    fn default() -> Self {
        Self::new()
    }
}

impl Clone for CompleteBinaryTree {
    fn clone(&self) -> Self {
        Self {
            root: Self::clone_subtree(&self.root),
            size: self.size,
        }
    }
}

impl CompleteBinaryTree {
    pub fn new() -> Self {
        Self {
            root: None,
            size: 0,
        }
    }

    fn clone_subtree(node: &Option<Rc<RefCell<TreeNode>>>) -> Option<Rc<RefCell<TreeNode>>> {
        let rc_node = node.as_ref()?;
        let borrowed = rc_node.borrow();
        let cloned = TreeNode::new(borrowed.data);
        cloned.borrow_mut().left = Self::clone_subtree(&borrowed.left);
        cloned.borrow_mut().right = Self::clone_subtree(&borrowed.right);
        Some(cloned)
    }

    pub fn is_empty(&self) -> bool {
        self.root.is_none()
    }

    pub fn size(&self) -> usize {
        self.size
    }

    pub fn clear(&mut self) {
        self.root = None;
        self.size = 0;
    }

    pub fn insert(&mut self, val: f64) {
        let new_node = TreeNode::new(val);
        let root = match &self.root {
            Some(r) => Rc::clone(r),
            None => {
                self.root = Some(new_node);
                self.size = 1;
                return;
            }
        };

        let mut queue = VecDeque::new();
        queue.push_back(root);

        while let Some(current) = queue.pop_front() {
            let mut curr = current.borrow_mut();
            if curr.left.is_none() {
                curr.left = Some(new_node);
                self.size += 1;
                return;
            }
            if let Some(left) = &curr.left {
                queue.push_back(Rc::clone(left));
            }
            if curr.right.is_none() {
                curr.right = Some(new_node);
                self.size += 1;
                return;
            }
            if let Some(right) = &curr.right {
                queue.push_back(Rc::clone(right));
            }
        }
    }

    pub fn is_complete(&self) -> bool {
        let root = match &self.root {
            Some(r) => Rc::clone(r),
            None => return true,
        };

        let mut queue = VecDeque::new();
        queue.push_back(root);
        let mut must_be_leaf = false;

        while let Some(current) = queue.pop_front() {
            let curr = current.borrow();
            if let Some(left) = &curr.left {
                if must_be_leaf {
                    return false;
                }
                queue.push_back(Rc::clone(left));
            } else {
                must_be_leaf = true;
            }
            if let Some(right) = &curr.right {
                if must_be_leaf {
                    return false;
                }
                queue.push_back(Rc::clone(right));
            } else {
                must_be_leaf = true;
            }
        }
        true
    }

    pub fn search(&self, val: f64) -> bool {
        let root = match &self.root {
            Some(r) => Rc::clone(r),
            None => return false,
        };

        let mut queue = VecDeque::new();
        queue.push_back(root);

        while let Some(current) = queue.pop_front() {
            let curr = current.borrow();
            if (curr.data - val).abs() < EPS {
                return true;
            }
            if let Some(left) = &curr.left {
                queue.push_back(Rc::clone(left));
            }
            if let Some(right) = &curr.right {
                queue.push_back(Rc::clone(right));
            }
        }
        false
    }

    pub fn remove(&mut self, val: f64) -> bool {
        let root = match &self.root {
            Some(r) => Rc::clone(r),
            None => return false,
        };

        if root.borrow().left.is_none() && root.borrow().right.is_none() {
            if (root.borrow().data - val).abs() < EPS {
                self.root = None;
                self.size = 0;
                return true;
            }
            return false;
        }

        let mut queue = VecDeque::new();
        queue.push_back((root, None::<Rc<RefCell<TreeNode>>>));

        let mut target_node: Option<Rc<RefCell<TreeNode>>> = None;
        let mut last_node: Option<Rc<RefCell<TreeNode>>> = None;
        let mut last_parent: Option<Rc<RefCell<TreeNode>>> = None;

        while let Some((curr, parent)) = queue.pop_front() {
            if (curr.borrow().data - val).abs() < EPS && target_node.is_none() {
                target_node = Some(Rc::clone(&curr));
            }
            last_node = Some(Rc::clone(&curr));
            last_parent = parent;

            let c = curr.borrow();
            if let Some(left) = &c.left {
                queue.push_back((Rc::clone(left), Some(Rc::clone(&curr))));
            }
            if let Some(right) = &c.right {
                queue.push_back((Rc::clone(right), Some(Rc::clone(&curr))));
            }
        }

        let target = match target_node {
            Some(t) => t,
            None => return false,
        };
        let last = match last_node {
            Some(l) => l,
            None => return false,
        };

        let last_val = last.borrow().data;
        target.borrow_mut().data = last_val;

        if let Some(parent) = last_parent {
            let mut p = parent.borrow_mut();
            let remove_right = p.right.as_ref().is_some_and(|r| Rc::ptr_eq(r, &last));
            if remove_right {
                p.right = None;
            } else {
                p.left = None;
            }
        }

        self.size -= 1;
        true
    }

    fn inorder_helper(node: &Option<Rc<RefCell<TreeNode>>>, res: &mut Vec<f64>) {
        if let Some(n) = node {
            let curr = n.borrow();
            Self::inorder_helper(&curr.left, res);
            res.push(curr.data);
            Self::inorder_helper(&curr.right, res);
        }
    }

    fn preorder_helper(node: &Option<Rc<RefCell<TreeNode>>>, res: &mut Vec<f64>) {
        if let Some(n) = node {
            let curr = n.borrow();
            res.push(curr.data);
            Self::preorder_helper(&curr.left, res);
            Self::preorder_helper(&curr.right, res);
        }
    }

    fn postorder_helper(node: &Option<Rc<RefCell<TreeNode>>>, res: &mut Vec<f64>) {
        if let Some(n) = node {
            let curr = n.borrow();
            Self::postorder_helper(&curr.left, res);
            Self::postorder_helper(&curr.right, res);
            res.push(curr.data);
        }
    }

    pub fn to_bfs_vec(&self) -> Vec<f64> {
        let mut res = Vec::with_capacity(self.size);
        let root = match &self.root {
            Some(r) => Rc::clone(r),
            None => return res,
        };
        let mut queue = VecDeque::new();
        queue.push_back(root);
        while let Some(current) = queue.pop_front() {
            let curr = current.borrow();
            res.push(curr.data);
            if let Some(left) = &curr.left {
                queue.push_back(Rc::clone(left));
            }
            if let Some(right) = &curr.right {
                queue.push_back(Rc::clone(right));
            }
        }
        res
    }

    pub fn to_inorder_vec(&self) -> Vec<f64> {
        let mut res = Vec::with_capacity(self.size);
        Self::inorder_helper(&self.root, &mut res);
        res
    }

    pub fn to_preorder_vec(&self) -> Vec<f64> {
        let mut res = Vec::with_capacity(self.size);
        Self::preorder_helper(&self.root, &mut res);
        res
    }

    pub fn to_postorder_vec(&self) -> Vec<f64> {
        let mut res = Vec::with_capacity(self.size);
        Self::postorder_helper(&self.root, &mut res);
        res
    }

    pub fn find_successor(&self, val: f64) -> Option<f64> {
        let elements = self.to_inorder_vec();
        for (i, &v) in elements.iter().enumerate() {
            if (v - val).abs() < EPS {
                return elements.get(i + 1).copied();
            }
        }
        None
    }

    pub fn find_predecessor(&self, val: f64) -> Option<f64> {
        let elements = self.to_inorder_vec();
        for (i, &v) in elements.iter().enumerate() {
            if (v - val).abs() < EPS {
                return if i > 0 { Some(elements[i - 1]) } else { None };
            }
        }
        None
    }

    fn print_vec(vals: &[f64]) {
        if vals.is_empty() {
            println!("(empty tree)");
            return;
        }
        for (i, val) in vals.iter().enumerate() {
            if i > 0 {
                print!(" ");
            }
            print!("{val}");
        }
        println!();
    }

    pub fn print_bfs(&self) {
        Self::print_vec(&self.to_bfs_vec());
    }

    pub fn print_inorder(&self) {
        Self::print_vec(&self.to_inorder_vec());
    }

    pub fn print_preorder(&self) {
        Self::print_vec(&self.to_preorder_vec());
    }

    pub fn print_postorder(&self) {
        Self::print_vec(&self.to_postorder_vec());
    }

    fn print_tree_helper(node: &Rc<RefCell<TreeNode>>, prefix: &str, is_left: bool) {
        let curr = node.borrow();
        let branch = if is_left { "├── " } else { "└── " };
        println!("{prefix}{branch}{}", curr.data);
        let next_prefix = format!("{prefix}{}", if is_left { "│   " } else { "    " });
        match (&curr.left, &curr.right) {
            (Some(left), Some(right)) => {
                Self::print_tree_helper(left, &next_prefix, true);
                Self::print_tree_helper(right, &next_prefix, false);
            }
            (Some(left), None) => Self::print_tree_helper(left, &next_prefix, false),
            (None, Some(right)) => Self::print_tree_helper(right, &next_prefix, false),
            (None, None) => {}
        }
    }

    pub fn print_tree(&self) {
        let root = match &self.root {
            Some(r) => r,
            None => {
                println!("(empty tree)");
                return;
            }
        };
        let r = root.borrow();
        println!("{}", r.data);
        match (&r.left, &r.right) {
            (Some(left), Some(right)) => {
                Self::print_tree_helper(left, "", true);
                Self::print_tree_helper(right, "", false);
            }
            (Some(left), None) => Self::print_tree_helper(left, "", false),
            (None, Some(right)) => Self::print_tree_helper(right, "", false),
            (None, None) => {}
        }
    }
}
