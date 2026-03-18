# VIVA PREPARATION CHEAT SHEET
## Movie Streaming & Recommendation System

---

## 🎯 QUICK ANSWERS FOR COMMON VIVA QUESTIONS

### 1. "What is your project about?"

**Answer:**
"My project is a Movie Streaming and Recommendation System built using C++ and SFML. It demonstrates the practical application of 7 core data structures: Doubly Linked List, Binary Search Tree, Hash Table, Stack, Queue, Max Heap, and Graph. The system allows users to browse movies, view trending content, maintain a watch-later list, and receive personalized recommendations based on their viewing history."

---

### 2. "Which data structures did you use and why?"

**Answer:**

| Data Structure | Purpose | Reason |
|----------------|---------|--------|
| **Doubly Linked List** | Store all movies | Dynamic size, bidirectional traversal |
| **Binary Search Tree** | Search by name | O(log n) search time |
| **Hash Table** | Category-wise access | O(1) average lookup |
| **Stack** | Recently watched | LIFO - most recent first |
| **Queue** | Watch later list | FIFO - maintains order |
| **Max Heap** | Trending movies | Quick access to max element |
| **Graph** | Movie similarity | Represents relationships |

---

### 3. "Explain your Doubly Linked List implementation"

**Answer:**
"I used a doubly linked list to store all movies. Each node contains a Movie object and two pointers: 'next' and 'prev'. I maintain both head and tail pointers for O(1) insertion at the end. The structure allows bidirectional traversal, making it easy to display movies in any order. I chose this over a singly linked list because it provides more flexibility for future enhancements like reverse browsing."

**Key Code:**
```cpp
class MovieNode {
    Movie movie;
    MovieNode* next;
    MovieNode* prev;
};
```

---

### 4. "Why did you use BST for searching?"

**Answer:**
"Binary Search Tree provides O(log n) average search time, which is much better than linear search's O(n). When a user searches for a movie by name, BST allows efficient searching by comparing movie names and traversing left or right. The tree is built by comparing movie names alphabetically during insertion."

**Time Complexity:**
- Insert: O(log n) average
- Search: O(log n) average
- Worst case (skewed): O(n)

---

### 5. "Explain your Hash Table implementation"

**Answer:**
"I implemented a hash table with chaining for collision resolution. The hash function sums ASCII values of the category name and takes modulo of table size (10). Movies in the same category are stored in a linked list at that bucket. This gives O(1) average access time for category-based queries."

**Hash Function:**
```cpp
int hashFunction(const char* category) {
    int sum = 0;
    for (int i = 0; category[i] != '\0'; i++) {
        sum += category[i];
    }
    return sum % HASH_SIZE;
}
```

---

### 6. "How does the Stack work for watch history?"

**Answer:**
"Stack follows LIFO (Last In First Out) principle. When a user watches a movie, it's pushed onto the stack. The most recently watched movie is at the top. When displaying history, we pop from top, showing recent movies first. I used a fixed-size array implementation with a 'top' pointer that tracks the stack top."

**Operations:**
- Push: O(1)
- Pop: O(1)
- Get Recent: O(n) where n = stack size

---

### 7. "Explain Queue for Watch Later"

**Answer:**
"Queue follows FIFO (First In First Out) principle. Movies are added to the rear and removed from the front, maintaining the order in which user added them. I used a circular array implementation with 'front' and 'rear' pointers. This is perfect for a watch-later playlist where first-added movies should be watched first."

**Why Circular?**
"Circular array prevents wastage of space. When rear reaches the end, it wraps around to the beginning if space is available."

---

### 8. "How does Max Heap work for trending?"

**Answer:**
"Max Heap keeps the highest-value element at the root. I calculate a trending score as: views + (rating × 1000). Movies with higher scores bubble up. To get top 10 trending movies, I extract the max element 10 times. Each extraction takes O(log n) time due to heapify operations."

**Heapify Process:**
- Compare node with children
- Swap with larger child if needed
- Recursively heapify affected subtree

---

### 9. "Explain the Graph structure"

**Answer:**
"I used an adjacency matrix to represent movie relationships. Rows and columns represent movies. If two movies belong to the same category, I set matrix[i][j] = 1, creating an edge. This helps find similar movies quickly. Given a movie, I check its row in the matrix to find all connected (similar) movies in O(V) time."

**Why Adjacency Matrix?**
- Simple to implement
- O(1) edge lookup
- Good for dense graphs

---

### 10. "How does your Recommendation System work?"

**Answer:**
"My recommendation system tracks user watch history using a stack. It follows these steps:

1. **Collect History**: Get all watched movies from stack
2. **Analyze Categories**: Count which categories user watches most
3. **Find Favorite**: Identify the most-watched category
4. **Fetch Movies**: Use hash table to get all movies from that category
5. **Filter**: Exclude already-watched movies
6. **Recommend**: Return top 10 unwatched movies

This is a simple content-based filtering approach. Real systems use collaborative filtering and machine learning, but this demonstrates the basic concept."

---

### 11. "What is time complexity of your operations?"

**Answer:**

| Operation | Complexity | Reason |
|-----------|-----------|--------|
| Insert movie to list | O(1) | Tail pointer available |
| Search in BST | O(log n) | Binary search property |
| Get by category | O(1) | Hash table lookup |
| Push to stack | O(1) | Array insertion |
| Enqueue | O(1) | Circular array |
| Get top trending | O(n log n) | Heap extraction |
| Find similar movies | O(V) | Graph traversal |

---

### 12. "Why didn't you use STL containers?"

**Answer:**
"The project requirement was to implement data structures manually to demonstrate understanding of internal workings. Using STL would hide the implementation details. By coding from scratch, I learned how linked lists manage pointers, how heaps maintain heap property, how hash tables handle collisions, etc. This is essential for DSA learning."

---

### 13. "How do you handle memory management?"

**Answer:**
"I use dynamic memory allocation with 'new' operator for creating nodes in linked lists, BST, and hash tables. Each data structure has a destructor that uses 'delete' to free allocated memory, preventing memory leaks. For example, MovieList destructor traverses the list and deletes each node."

**Example:**
```cpp
~MovieList() {
    MovieNode* temp = head;
    while (temp != NULL) {
        MovieNode* next = temp->next;
        delete temp;
        temp = next;
    }
}
```

---

### 14. "What are the limitations of your project?"

**Answer:**
"1. **No Persistence**: Data resets on restart (no file/database)
2. **Fixed Capacity**: Some structures have fixed array sizes
3. **Simple UI**: Basic GUI without animations
4. **Single User**: No multi-user support
5. **Image Loading**: Paths stored but images not displayed
6. **BST Worst Case**: Can become O(n) if unbalanced"

---

### 15. "How can you improve this project?"

**Answer:**
"1. **File Handling**: Save/load movies from files
2. **Database**: Use SQLite for persistence
3. **Balanced BST**: Implement AVL or Red-Black tree
4. **Better UI**: Add movie posters and animations
5. **Search Feature**: Add search bar in GUI
6. **User Profiles**: Multiple user accounts
7. **Advanced AI**: Implement collaborative filtering
8. **Delete Feature**: Remove from watch later
9. **User Ratings**: Let users rate movies
10. **Sorting**: Sort by rating, views, alphabetically"

---

### 16. "Explain collision handling in Hash Table"

**Answer:**
"I use chaining for collision resolution. If two categories hash to the same index, they form a linked list at that bucket. When inserting, I add the new node at the beginning of the chain (O(1)). When searching, I traverse the chain to find the matching category. This is simple and works well for moderate load factors."

**Alternative:**
"Open addressing with linear probing could be used, but chaining is simpler to implement and doesn't have clustering issues."

---

### 17. "Why did you use character arrays instead of strings?"

**Answer:**
"I used C-style character arrays (char[]) to keep the code more fundamental and closer to low-level memory management. This demonstrates understanding of arrays and pointers. In production code, std::string would be preferred, but for learning DSA, character arrays show how strings work internally."

---

### 18. "How is your heap different from BST?"

**Answer:**

| Aspect | Heap | BST |
|--------|------|-----|
| **Property** | Parent ≥ Children | Left < Parent < Right |
| **Structure** | Complete binary tree | Can be skewed |
| **Purpose** | Find max/min quickly | Search efficiently |
| **Ordering** | Partial ordering | Total ordering |
| **Traversal** | Level order matters | In-order gives sorted |

"Heap is optimized for max/min extraction, while BST is optimized for searching."

---

### 19. "What happens when Stack/Queue is full?"

**Answer:**

**Stack (History):**
"When stack is full and a new movie is watched, I shift all elements down by one position and add the new movie at the top. This ensures the 10 most recent movies are always maintained."

**Queue (Watch Later):**
"When queue is full (20 movies), new additions are ignored. User should watch some movies first to free space. Alternatively, I could implement a dynamic queue that expands automatically."

---

### 20. "Demonstrate your project working"

**Answer (Demo Flow):**

"Let me demonstrate:

1. **Launch**: You see the main menu
2. **All Movies**: Shows complete list from linked list (25 movies)
3. **Trending**: Displays top 10 from max heap based on views+rating
4. **Category**: Filter by Action - shows movies from hash table
5. **Watch Movies**: I'll click 'Watch Now' on 3 Action movies
6. **Recommendations**: Now shows unwatched Action movies (learned my preference)
7. **Watch Later**: Add a movie to queue
8. **Movie Detail**: Click any movie to see full information

This demonstrates all data structures working together in a real application."

---

## 🎯 KEY POINTS TO REMEMBER

1. **Always explain WHY you chose a data structure**, not just WHAT it is
2. **Know time complexities** of all operations
3. **Be ready to write code** for any function on board
4. **Understand trade-offs** (e.g., array vs linked list)
5. **Practice explaining** in simple language
6. **Know your limitations** and improvements
7. **Be confident** but honest if you don't know something

---

## 📝 COMMON MISTAKES TO AVOID

❌ "I used linked list because it was easy"  
✅ "I used linked list for dynamic size and O(1) insertion"

❌ "Hash table is fast"  
✅ "Hash table provides O(1) average lookup due to direct addressing"

❌ "I don't know the complexity"  
✅ "The insertion takes O(1) time because I maintain a tail pointer"

❌ Reading from notes during demo  
✅ Speaking naturally and demonstrating confidently

---

## 🏆 CONFIDENCE BOOSTERS

- You implemented **7 data structures** from scratch
- Your project has a **real-world application**
- The code is **well-organized** and commented
- You understand **why** each structure is used
- You can **demonstrate** everything working
- Your **recommendation system** shows algorithm thinking

**Remember**: Examiners appreciate honesty and understanding over pretending to know everything!

---

## 💡 FINAL TIPS

1. **Practice demo** 3-4 times before viva
2. **Trace one insertion** for each data structure on paper
3. **Be ready to modify code** (e.g., add a new movie)
4. **Know your movie data** (don't fumble on examples)
5. **Stay calm** - you built this, you understand it!

---

**Good Luck! You've got this! 🎓**
