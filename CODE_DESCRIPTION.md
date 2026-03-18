# 📝 CODE DESCRIPTION
## Detailed Code Documentation

This document provides an in-depth explanation of every major component, class, and function in the Movie Streaming System.

---

## 📑 Table of Contents

1. [File Structure](#file-structure)
2. [Header Includes](#header-includes)
3. [Class Descriptions](#class-descriptions)
4. [Data Structure Implementations](#data-structure-implementations)
5. [Algorithm Explanations](#algorithm-explanations)
6. [GUI Implementation](#gui-implementation)
7. [Helper Functions](#helper-functions)

---

## 📂 File Structure

**Main File**: `NetflixStyle_WithRealImages_FINAL.cpp`
- **Lines**: ~1,600
- **Classes**: 14
- **Methods**: 80+
- **Functions**: 5+

---

## 📚 Header Includes

```cpp
#include <SFML/Graphics.hpp>  // SFML GUI library
#include <iostream>            // Console I/O
#include <cstring>             // String manipulation (strcpy, strcmp)
#include <cmath>               // Mathematical operations
#include <map>                 // STL map for ImageCache (only exception)
using namespace std;
```

**Why these headers?**
- `SFML/Graphics.hpp`: Complete SFML graphics module
- `iostream`: For debugging and console output
- `cstring`: C-style string functions (no std::string used)
- `cmath`: For potential mathematical calculations
- `map`: ONLY for image caching (rest are custom data structures)

---

## 🎭 Class Descriptions

### 1. Movie Class
**Purpose**: Store individual movie information

```cpp
class Movie {
private:
    char name[100];          // Movie title
    char description[500];   // Movie description
    char category[50];       // Genre/Category
    float rating;            // Rating out of 10
    int views;               // View count
    char imagePath[200];     // Path to poster image

public:
    Movie();                 // Constructor
    
    // Setters
    void setName(const char* n);
    void setDescription(const char* d);
    void setCategory(const char* c);
    void setRating(float r);
    void setViews(int v);
    void setImagePath(const char* path);
    
    // Getters
    const char* getName() const;
    const char* getDescription() const;
    const char* getCategory() const;
    float getRating() const;
    int getViews() const;
    const char* getImagePath() const;
    
    // Methods
    void incrementViews();   // Increment view counter
    void display() const;    // Print to console
};
```

**Key Design Decisions**:
1. **C-style strings** (char arrays) instead of std::string for educational purposes
2. **Const correctness** in getters to prevent modification
3. **Fixed-size arrays** for simplicity and memory predictability

**Why incrementViews()?**
- Called when user watches a movie
- Updates trending scores
- Demonstrates state modification

---

### 2. ImageCache Class
**Purpose**: Load and cache movie poster textures

```cpp
class ImageCache {
private:
    map<string, sf::Texture*> textures;  // Cache: path → texture
    sf::Texture* fallbackTexture;        // Gray placeholder

public:
    ImageCache();
    sf::Texture* loadTexture(const char* imagePath);
    sf::Texture* getFallbackTexture();
    ~ImageCache();  // Cleanup textures
};
```

**Why use caching?**
- **Performance**: Load each image only once
- **Memory**: Share texture between sprites
- **Fallback**: Graceful degradation if image missing

**Implementation Details**:

```cpp
sf::Texture* ImageCache::loadTexture(const char* imagePath) {
    string key(imagePath);
    
    // Check cache first
    if (textures.find(key) != textures.end()) {
        return textures[key];  // O(log n) lookup
    }
    
    // Load new texture
    sf::Texture* texture = new sf::Texture();
    if (texture->loadFromFile(imagePath)) {
        textures[key] = texture;
        return texture;
    }
    
    // Failed → use fallback
    delete texture;
    return getFallbackTexture();
}
```

**Memory Management**:
- Uses `new` for dynamic allocation
- Destructor deletes all textures
- Prevents memory leaks

---

## 🗂️ Data Structure Implementations

### 1. Doubly Linked List (MovieList)

**Structure**:
```cpp
class MovieNode {
public:
    Movie movie;
    MovieNode* next;
    MovieNode* prev;
};

class MovieList {
private:
    MovieNode* head;
    MovieNode* tail;
    int count;
};
```

**Why Doubly Linked?**
- Bidirectional traversal possible
- Easy deletion from any position
- Maintain tail pointer for O(1) insertion at end

**Key Method: insertMovie()**
```cpp
void MovieList::insertMovie(Movie m) {
    MovieNode* newNode = new MovieNode();
    newNode->movie = m;
    
    if (head == NULL) {
        // First node
        head = tail = newNode;
    } else {
        // Add at end
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    count++;
}
```

**Time Complexity**: O(1)
**Space Complexity**: O(n)

**Key Method: incrementMovieViews()**
```cpp
void MovieList::incrementMovieViews(const char* movieName) {
    MovieNode* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->movie.getName(), movieName) == 0) {
            temp->movie.incrementViews();
            return;
        }
        temp = temp->next;
    }
}
```

**Time Complexity**: O(n)
**Why important**: Updates view count in main list when movie watched

---

### 2. Binary Search Tree (MovieBST)

**Structure**:
```cpp
class BSTNode {
public:
    Movie movie;
    BSTNode* left;
    BSTNode* right;
};

class MovieBST {
private:
    BSTNode* root;
    BSTNode* insertHelper(BSTNode* node, Movie m);
    Movie* searchHelper(BSTNode* node, const char* name);
    void searchPartialHelper(BSTNode* node, const char* partial, 
                             Movie result[], int& count, int max);
};
```

**Key Method: insertHelper() - Recursive**
```cpp
BSTNode* MovieBST::insertHelper(BSTNode* node, Movie m) {
    if (node == NULL) {
        // Base case: create new node
        BSTNode* newNode = new BSTNode();
        newNode->movie = m;
        return newNode;
    }
    
    // Recursive case: compare and recurse
    if (strcmp(m.getName(), node->movie.getName()) < 0) {
        node->left = insertHelper(node->left, m);
    } else {
        node->right = insertHelper(node->right, m);
    }
    return node;
}
```

**Comparison Logic**: Uses `strcmp()` for lexicographical ordering

**Key Method: searchPartial() - For Search Bar**
```cpp
void MovieBST::searchPartialHelper(BSTNode* node, 
                                    const char* partialName, 
                                    Movie result[], 
                                    int& count, 
                                    int maxResults) {
    if (node == NULL || count >= maxResults) return;
    
    // Convert to lowercase for case-insensitive search
    char movieLower[100], searchLower[100];
    strcpy(movieLower, node->movie.getName());
    strcpy(searchLower, partialName);
    
    for (int i = 0; movieLower[i]; i++) 
        movieLower[i] = tolower(movieLower[i]);
    for (int i = 0; searchLower[i]; i++) 
        searchLower[i] = tolower(searchLower[i]);
    
    // In-order traversal
    searchPartialHelper(node->left, partialName, result, count, maxResults);
    
    // Check current node
    if (strstr(movieLower, searchLower) != NULL && count < maxResults) {
        result[count++] = node->movie;
    }
    
    // Continue right subtree
    searchPartialHelper(node->right, partialName, result, count, maxResults);
}
```

**Algorithm Explanation**:
1. Traverse entire tree (in-order)
2. Convert both strings to lowercase
3. Use `strstr()` to check if search term is substring
4. Add to results if match found

**Time Complexity**: O(n) for partial search (must check all nodes)

---

### 3. Hash Table (MovieHashTable)

**Structure**:
```cpp
#define HASH_SIZE 10

class HashNode {
public:
    Movie movie;
    HashNode* next;  // For chaining
};

class MovieHashTable {
private:
    HashNode* table[HASH_SIZE];
    int hashFunction(const char* category);
};
```

**Hash Function**:
```cpp
int MovieHashTable::hashFunction(const char* category) {
    int sum = 0;
    for (int i = 0; category[i] != '\0'; i++) {
        sum += category[i];  // Sum ASCII values
    }
    return sum % HASH_SIZE;  // Modulo to fit in table
}
```

**Why this hash function?**
- Simple to implement
- Fast computation O(k) where k = string length
- Reasonable distribution for small dataset

**Example**:
- "Action" → ASCII sum = 65+99+116+105+111+110 = 606
- 606 % 10 = 6 → bucket 6

**Collision Handling: Chaining**
```cpp
void MovieHashTable::insert(Movie m) {
    int index = hashFunction(m.getCategory());
    
    HashNode* newNode = new HashNode();
    newNode->movie = m;
    
    // Insert at beginning of chain
    newNode->next = table[index];
    table[index] = newNode;
}
```

**Retrieval**:
```cpp
void MovieHashTable::getMoviesByCategory(const char* category, 
                                          Movie result[], 
                                          int& resultCount) {
    int index = hashFunction(category);
    HashNode* temp = table[index];
    resultCount = 0;
    
    while (temp != NULL) {
        if (strcmp(temp->movie.getCategory(), category) == 0) {
            result[resultCount++] = temp->movie;
        }
        temp = temp->next;
    }
}
```

**Time Complexity**:
- Insert: O(1)
- Retrieve: O(k) where k = movies in bucket

---

### 4. Stack (MovieStack)

**Structure**:
```cpp
#define STACK_SIZE 10

class MovieStack {
private:
    Movie stack[STACK_SIZE];
    int top;  // Index of top element
};
```

**Why fixed size?**
- Simplicity
- Reasonable limit for "recent" history
- Predictable memory usage

**Push Operation**:
```cpp
void MovieStack::push(Movie m) {
    if (top < STACK_SIZE - 1) {
        // Normal push
        stack[++top] = m;
    } else {
        // Stack full: shift all elements down
        for (int i = 0; i < STACK_SIZE - 1; i++) {
            stack[i] = stack[i + 1];
        }
        stack[top] = m;  // top stays at STACK_SIZE-1
    }
}
```

**Design Decision**: When full, remove oldest instead of rejecting new

**Get Recent**:
```cpp
void MovieStack::getRecent(Movie result[], int& count) {
    count = 0;
    for (int i = top; i >= 0; i--) {
        result[count++] = stack[i];
    }
}
```

**Returns in reverse order**: Most recent first (LIFO)

---

### 5. Queue (MovieQueue)

**Structure**:
```cpp
#define QUEUE_SIZE 20

class MovieQueue {
private:
    Movie queue[QUEUE_SIZE];
    int front;
    int rear;
    int count;
};
```

**Circular Array Implementation**:
```
  front →  [_][_][_][X][X][X][_][_]  ← rear
```

**Enqueue**:
```cpp
void MovieQueue::enqueue(Movie m) {
    if (count < QUEUE_SIZE) {
        rear = (rear + 1) % QUEUE_SIZE;  // Circular increment
        queue[rear] = m;
        count++;
    }
}
```

**Why modulo?** Wraps around to beginning when reaching end

**Dequeue**:
```cpp
Movie MovieQueue::dequeue() {
    Movie m;
    if (count > 0) {
        m = queue[front];
        front = (front + 1) % QUEUE_SIZE;  // Circular increment
        count--;
    }
    return m;
}
```

**Advantages of Circular Array**:
- No wasted space
- O(1) operations
- No shifting required

---

### 6. Max Heap (MovieHeap)

**Structure**:
```cpp
#define HEAP_SIZE 50

class MovieHeap {
private:
    Movie heap[HEAP_SIZE];
    int size;
    
    float getScore(Movie m);
    void heapifyUp(int index);
    void heapifyDown(int index);
};
```

**Scoring Function**:
```cpp
float MovieHeap::getScore(Movie m) {
    return m.getViews() + (m.getRating() * 1000);
}
```

**Why this formula?**
- Views: Direct popularity metric
- Rating × 1000: Weights quality heavily
- Example: 
  - Views: 15,000, Rating: 9.0 → Score = 15,000 + 9,000 = 24,000
  - Views: 20,000, Rating: 7.0 → Score = 20,000 + 7,000 = 27,000

**HeapifyUp Algorithm**:
```cpp
void MovieHeap::heapifyUp(int index) {
    if (index == 0) return;  // Base case: at root
    
    int parent = (index - 1) / 2;
    
    if (getScore(heap[index]) > getScore(heap[parent])) {
        // Swap with parent
        Movie temp = heap[index];
        heap[index] = heap[parent];
        heap[parent] = temp;
        
        // Recursive call
        heapifyUp(parent);
    }
}
```

**Heap Property**: Parent ≥ Children (Max Heap)

**Get Top K Trending**:
```cpp
void MovieHeap::getTopTrending(Movie result[], int k, int& resultCount) {
    resultCount = 0;
    
    // Create temporary copy
    Movie tempHeap[HEAP_SIZE];
    int tempSize = size;
    for (int i = 0; i < size; i++) {
        tempHeap[i] = heap[i];
    }
    
    // Extract max k times
    for (int i = 0; i < k && tempSize > 0; i++) {
        result[resultCount++] = tempHeap[0];  // Root = max
        
        // Remove root
        tempHeap[0] = tempHeap[tempSize - 1];
        tempSize--;
        
        // Restore heap property
        // [heapifyDown logic here]
    }
}
```

**Why copy?** Preserve original heap for future queries

---

### 7. Graph (MovieGraph)

**Structure**:
```cpp
#define MAX_MOVIES 50

class MovieGraph {
private:
    Movie movies[MAX_MOVIES];
    int adjMatrix[MAX_MOVIES][MAX_MOVIES];
    int movieCount;
};
```

**Adjacency Matrix**: 50×50 = 2,500 integers

**Build Connections**:
```cpp
void MovieGraph::buildConnections() {
    for (int i = 0; i < movieCount; i++) {
        for (int j = i + 1; j < movieCount; j++) {
            if (strcmp(movies[i].getCategory(), 
                      movies[j].getCategory()) == 0) {
                // Same category → create edge
                adjMatrix[i][j] = 1;
                adjMatrix[j][i] = 1;
            }
        }
    }
}
```

**Connection Rule**: Movies in same category are similar

**Example Graph**:
```
Action Movies:
Dark Knight — Iron Man — Avengers — Gladiator

Drama Movies:
Godfather — Pulp Fiction — Shawshank — Fight Club
```

**Find Similar**:
```cpp
void MovieGraph::getSimilarMovies(const char* movieName, 
                                   Movie result[], 
                                   int& resultCount) {
    int index = findMovieIndex(movieName);
    resultCount = 0;
    
    if (index != -1) {
        for (int i = 0; i < movieCount; i++) {
            if (adjMatrix[index][i] == 1) {
                result[resultCount++] = movies[i];
            }
        }
    }
}
```

**Time Complexity**: O(n) - scan one row of matrix

---

## 🤖 Recommendation System

**Class**:
```cpp
class RecommendationSystem {
private:
    char watchHistory[100][100];  // Array of movie names
    int historyCount;
    MovieList* movieList;
    MovieHashTable* hashTable;
};
```

**Algorithm: Category-Based Collaborative Filtering**

**Step 1: Track History**
```cpp
void RecommendationSystem::addToHistory(const char* movieName) {
    if (historyCount < 100) {
        strcpy(watchHistory[historyCount], movieName);
        historyCount++;
    }
}
```

**Step 2: Find Favorite Category**
```cpp
void RecommendationSystem::getMostWatchedCategory(char* resultCategory) {
    char categories[20][50];
    int categoryCount[20] = {0};
    int uniqueCategories = 0;
    
    // For each watched movie, find its category
    for (int i = 0; i < historyCount; i++) {
        MovieNode* temp = movieList->getHead();
        while (temp != NULL) {
            if (strcmp(temp->movie.getName(), watchHistory[i]) == 0) {
                // Found movie, increment its category count
                // [category counting logic]
                break;
            }
            temp = temp->next;
        }
    }
    
    // Find category with max count
    int maxCount = 0;
    int maxIndex = 0;
    for (int i = 0; i < uniqueCategories; i++) {
        if (categoryCount[i] > maxCount) {
            maxCount = categoryCount[i];
            maxIndex = i;
        }
    }
    
    strcpy(resultCategory, categories[maxIndex]);
}
```

**Step 3: Generate Recommendations**
```cpp
void RecommendationSystem::getRecommendations(Movie result[], 
                                               int& resultCount) {
    resultCount = 0;
    
    // Get favorite category
    char favCategory[50];
    getMostWatchedCategory(favCategory);
    
    // Get all movies from that category (Hash Table)
    Movie categoryMovies[30];
    int categoryCount = 0;
    hashTable->getMoviesByCategory(favCategory, categoryMovies, categoryCount);
    
    // Filter out already-watched movies
    for (int i = 0; i < categoryCount && resultCount < 10; i++) {
        bool alreadyWatched = false;
        for (int j = 0; j < historyCount; j++) {
            if (strcmp(categoryMovies[i].getName(), watchHistory[j]) == 0) {
                alreadyWatched = true;
                break;
            }
        }
        if (!alreadyWatched) {
            result[resultCount++] = categoryMovies[i];
        }
    }
}
```

**Example**:
```
Watch History:
1. Dark Knight (Action)
2. Iron Man (Action)
3. Inception (Sci-Fi)
4. Avengers (Action)

Category Frequency:
- Action: 3 times
- Sci-Fi: 1 time

Favorite: Action

Recommendations:
→ Get all Action movies from Hash Table
→ Remove: Dark Knight, Iron Man, Avengers (watched)
→ Suggest: Gladiator, Mad Max, Spider-Man
```

---

## 🎨 GUI Implementation

### Event Loop Structure

```cpp
int main() {
    // Initialize data structures
    MovieList movieList;
    MovieBST movieBST;
    // ... etc
    
    // Create window
    sf::RenderWindow window(sf::VideoMode({1400u, 800u}), "MOVFLIX");
    
    // Load font
    sf::Font font;
    font.openFromFile("DejaVuSans.ttf");
    
    // Game loop
    while (window.isOpen()) {
        // 1. Handle events
        while (auto event = window.pollEvent()) {
            // Process clicks, typing, etc.
        }
        
        // 2. Clear screen
        window.clear(sf::Color(20, 20, 30));
        
        // 3. Draw UI
        // [Draw navigation, content, etc.]
        
        // 4. Display
        window.display();
    }
}
```

### SFML 3.0.2 Event Handling

**Key Difference from SFML 2.x**: Uses `std::optional`

```cpp
while (auto event = window.pollEvent()) {
    // Check event type with is<>
    if (event->is<sf::Event::Closed>()) {
        window.close();
    }
    
    // Get event data with getIf<>
    if (auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
        int mouseX = mousePressed->position.x;
        int mouseY = mousePressed->position.y;
        // Process click
    }
}
```

### Drawing Movie Tiles

```cpp
for (int i = 0; i < trendingCount && i < 6; i++) {
    // 1. Load texture
    sf::Texture* texture = imageCache.loadTexture(trending[i].getImagePath());
    
    // 2. Create sprite
    sf::Sprite sprite(*texture);
    sprite.setPosition({20.f + i * 220.f, 120.f});
    
    // 3. Scale to fit tile
    sf::Vector2u texSize = texture->getSize();
    sprite.setScale({200.f / texSize.x, 160.f / texSize.y});
    
    // 4. Draw
    window.draw(sprite);
    
    // 5. Draw overlay with text
    sf::RectangleShape overlay({200.f, 40.f});
    overlay.setFillColor(sf::Color(0, 0, 0, 180));  // Semi-transparent
    window.draw(overlay);
    
    sf::Text movieName(font);
    movieName.setString(trending[i].getName());
    movieName.setPosition({25.f + i * 220.f, 245.f});
    window.draw(movieName);
}
```

### Click Detection Logic

```cpp
if (auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
    int mouseX = mousePressed->position.x;
    int mouseY = mousePressed->position.y;
    
    // Check if click is in trending section
    if (mouseY >= 120 && mouseY <= 300) {
        int col = (mouseX - 20) / 220;  // Which column?
        if (col >= 0 && col < 6) {
            selectedMovie = trending[col];
            currentScreen = MOVIE_DETAIL;
        }
    }
}
```

**Math Explanation**:
- Tiles start at x=20, each is 220px wide
- `(mouseX - 20) / 220` gives column index (0-5)
- Y-range 120-300 is the tile height

---

## 🛠️ Helper Functions

### initializeMovies()

```cpp
void initializeMovies(MovieList& list, MovieBST& bst, 
                      MovieHashTable& hash, MovieHeap& heap, 
                      MovieGraph& graph) {
    
    Movie movies[25];
    
    // Set up each movie
    movies[0].setName("The Dark Knight");
    movies[0].setDescription("Batman fights the Joker");
    movies[0].setCategory("Action");
    movies[0].setRating(9.0);
    movies[0].setViews(15000);
    movies[0].setImagePath("images/dark_knight.jpg");
    
    // ... 24 more movies
    
    // Insert into all data structures
    for (int i = 0; i < 25; i++) {
        list.insertMovie(movies[i]);
        bst.insert(movies[i]);
        hash.insert(movies[i]);
        heap.insert(movies[i]);
        graph.addMovie(movies[i]);
    }
    
    graph.buildConnections();
}
```

**Why insert into all structures?**
- Each structure serves different purpose
- MovieList: Main storage
- BST: Search
- Hash: Category access
- Heap: Trending
- Graph: Similarity

### getCategoryColor()

```cpp
sf::Color getCategoryColor(const char* category) {
    if (strcmp(category, "Action") == 0) return sf::Color(220, 50, 50);
    if (strcmp(category, "Drama") == 0) return sf::Color(80, 80, 180);
    if (strcmp(category, "Sci-Fi") == 0) return sf::Color(100, 200, 100);
    if (strcmp(category, "Romance") == 0) return sf::Color(255, 100, 150);
    if (strcmp(category, "Animation") == 0) return sf::Color(255, 200, 50);
    return sf::Color(128, 128, 128);  // Default gray
}
```

**Used for**: Fallback when images don't load

---

## 🔍 Time Complexity Summary

| Operation | Data Structure | Time | Space |
|-----------|----------------|------|-------|
| Add Movie | Linked List | O(1) | O(n) |
| Search Movie | BST | O(log n) | O(n) |
| Partial Search | BST | O(n) | O(n) |
| Get by Category | Hash Table | O(1) + O(k) | O(n) |
| Add to History | Stack | O(1) or O(n) | O(10) |
| Add Watch Later | Queue | O(1) | O(20) |
| Insert Trending | Heap | O(log n) | O(n) |
| Get Top K | Heap | O(k log n) | O(n) |
| Build Graph | Graph | O(n²) | O(n²) |
| Find Similar | Graph | O(n) | O(n²) |
| Recommend | Multiple | O(h + c) | O(h) |

Where:
- n = total movies (25)
- k = top K results
- h = history size
- c = movies in category

---

## 🎓 Educational Insights

### Why No STL?

**Decision**: Implement everything from scratch
**Reason**: Educational project to learn data structures

**Only Exception**: `std::map` in ImageCache
**Why allowed**: Not the focus of learning, needed for practical implementation

### Memory Management Patterns

**Manual Allocation**:
```cpp
MovieNode* newNode = new MovieNode();  // Allocate
// ... use node
delete newNode;  // Deallocate
```

**RAII Pattern**:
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

**Destructor** ensures no memory leaks

### Design Patterns

1. **Singleton**: ImageCache (one instance)
2. **Factory**: initializeMovies() creates all objects
3. **Iterator**: Linked list traversal
4. **Strategy**: Different recommendation algorithms possible
5. **Observer**: Event-driven GUI

---

## 🚀 Optimization Opportunities

### Current Limitations:
1. **Linear search** in some operations
2. **No database** (data lost on exit)
3. **Fixed array sizes**
4. **No multithreading**

### Possible Improvements:
1. **Trie** for faster prefix search
2. **B-Tree** for disk-based storage
3. **Dynamic arrays** for scalability
4. **Thread pool** for image loading

---

## 📊 Code Statistics

- **Total Lines**: ~1,600
- **Functions**: 80+
- **Classes**: 14
- **Data Structures**: 7
- **Comments**: 200+
- **Test Cases**: 25 movies

---

**Last Updated**: December 25, 2024
**Version**: 1.0.0
**Author**: [Your Name]
