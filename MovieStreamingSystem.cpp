#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstring>
#include <cmath>
#include <map>
using namespace std;

// ============================================
// MOVIE CLASS - Basic movie information
// ============================================
class Movie {
private:
    char name[100];
    char description[500];
    char category[50];
    float rating;
    int views;
    char imagePath[200];

public:
    // Constructor
    Movie() {
        strcpy(name, "");
        strcpy(description, "");
        strcpy(category, "");
        rating = 0.0;
        views = 0;
        strcpy(imagePath, "");
    }

    // Setters
    void setName(const char* n) { strcpy(name, n); }
    void setDescription(const char* d) { strcpy(description, d); }
    void setCategory(const char* c) { strcpy(category, c); }
    void setRating(float r) { rating = r; }
    void setViews(int v) { views = v; }
    void setImagePath(const char* path) { strcpy(imagePath, path); }

    // Getters
    const char* getName() const { return name; }
    const char* getDescription() const { return description; }
    const char* getCategory() const { return category; }
    float getRating() const { return rating; }
    int getViews() const { return views; }
    const char* getImagePath() const { return imagePath; }

    // Increment views
    void incrementViews() { views++; }

    // Display movie info
    void display() const {
        cout << "Movie: " << name << " | Category: " << category 
             << " | Rating: " << rating << " | Views: " << views << endl;
    }
};

// ============================================
// IMAGE CACHE - Load and cache movie images
// ============================================
class ImageCache {
private:
    map<string, sf::Texture*> textures;
    sf::Texture* fallbackTexture;

public:
    ImageCache() {
        fallbackTexture = NULL;
    }

    // Load a texture and cache it
    sf::Texture* loadTexture(const char* imagePath) {
        string key(imagePath);
        
        // Check if already cached
        if (textures.find(key) != textures.end()) {
            return textures[key];
        }

        // Load new texture
        sf::Texture* texture = new sf::Texture();
        if (texture->loadFromFile(imagePath)) {
            textures[key] = texture;
            cout << "  ✅ Loaded image: " << imagePath << endl;
            return texture;
        } else {
            cout << "  ⚠️  Failed to load: " << imagePath << endl;
            delete texture;
            return getFallbackTexture();
        }
    }

    // Get or create fallback texture (colored rectangle)
    sf::Texture* getFallbackTexture() {
        if (fallbackTexture == NULL) {
            fallbackTexture = new sf::Texture();
            sf::Image img;
            img.resize(sf::Vector2u(200, 300), sf::Color(100, 100, 100));
            if (!fallbackTexture->loadFromImage(img)) {
                cout << "  ⚠️  Failed to create fallback texture" << endl;
            }
        }
        return fallbackTexture;
    }

    ~ImageCache() {
        for (auto& pair : textures) {
            delete pair.second;
        }
        if (fallbackTexture) {
            delete fallbackTexture;
        }
    }
};

// ============================================
// DOUBLY LINKED LIST - Store all movies
// ============================================
class MovieNode {
public:
    Movie movie;
    MovieNode* next;
    MovieNode* prev;

    MovieNode() {
        next = NULL;
        prev = NULL;
    }
};

class MovieList {
private:
    MovieNode* head;
    MovieNode* tail;
    int count;

public:
    MovieList() {
        head = NULL;
        tail = NULL;
        count = 0;
    }

    void insertMovie(Movie m) {
        MovieNode* newNode = new MovieNode();
        newNode->movie = m;

        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    MovieNode* getHead() { return head; }
    int getCount() { return count; }

    // Find movie by name and increment its views
    void incrementMovieViews(const char* movieName) {
        MovieNode* temp = head;
        while (temp != NULL) {
            if (strcmp(temp->movie.getName(), movieName) == 0) {
                temp->movie.incrementViews();
                cout << "  📈 Views incremented for: " << movieName << " (Now: " << temp->movie.getViews() << ")" << endl;
                return;
            }
            temp = temp->next;
        }
    }

    void displayAll() {
        MovieNode* temp = head;
        cout << "\n=== All Movies ===" << endl;
        while (temp != NULL) {
            temp->movie.display();
            temp = temp->next;
        }
    }

    ~MovieList() {
        MovieNode* temp = head;
        while (temp != NULL) {
            MovieNode* next = temp->next;
            delete temp;
            temp = next;
        }
    }
};

// ============================================
// BINARY SEARCH TREE - Search movies by name
// ============================================
class BSTNode {
public:
    Movie movie;
    BSTNode* left;
    BSTNode* right;

    BSTNode() {
        left = NULL;
        right = NULL;
    }
};

class MovieBST {
private:
    BSTNode* root;

    BSTNode* insertHelper(BSTNode* node, Movie m) {
        if (node == NULL) {
            BSTNode* newNode = new BSTNode();
            newNode->movie = m;
            return newNode;
        }

        if (strcmp(m.getName(), node->movie.getName()) < 0) {
            node->left = insertHelper(node->left, m);
        } else {
            node->right = insertHelper(node->right, m);
        }
        return node;
    }

    Movie* searchHelper(BSTNode* node, const char* name) {
        if (node == NULL) {
            return NULL;
        }

        int cmp = strcmp(name, node->movie.getName());
        if (cmp == 0) {
            return &(node->movie);
        } else if (cmp < 0) {
            return searchHelper(node->left, name);
        } else {
            return searchHelper(node->right, name);
        }
    }

    void searchPartialHelper(BSTNode* node, const char* partialName, Movie result[], int& count, int maxResults) {
        if (node == NULL || count >= maxResults) return;

        char movieLower[100], searchLower[100];
        strcpy(movieLower, node->movie.getName());
        strcpy(searchLower, partialName);
        
        for (int i = 0; movieLower[i]; i++) movieLower[i] = tolower(movieLower[i]);
        for (int i = 0; searchLower[i]; i++) searchLower[i] = tolower(searchLower[i]);

        searchPartialHelper(node->left, partialName, result, count, maxResults);

        if (strstr(movieLower, searchLower) != NULL && count < maxResults) {
            result[count++] = node->movie;
        }

        searchPartialHelper(node->right, partialName, result, count, maxResults);
    }

public:
    MovieBST() {
        root = NULL;
    }

    void insert(Movie m) {
        root = insertHelper(root, m);
    }

    Movie* search(const char* name) {
        return searchHelper(root, name);
    }

    void searchPartial(const char* partialName, Movie result[], int& resultCount, int maxResults) {
        resultCount = 0;
        searchPartialHelper(root, partialName, result, resultCount, maxResults);
    }
};

// ============================================
// HASH TABLE - Category-wise movie storage
// ============================================
#define HASH_SIZE 10

class HashNode {
public:
    Movie movie;
    HashNode* next;

    HashNode() {
        next = NULL;
    }
};

class MovieHashTable {
private:
    HashNode* table[HASH_SIZE];

    int hashFunction(const char* category) {
        int sum = 0;
        for (int i = 0; category[i] != '\0'; i++) {
            sum += category[i];
        }
        return sum % HASH_SIZE;
    }

public:
    MovieHashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            table[i] = NULL;
        }
    }

    void insert(Movie m) {
        int index = hashFunction(m.getCategory());
        
        HashNode* newNode = new HashNode();
        newNode->movie = m;
        
        newNode->next = table[index];
        table[index] = newNode;
    }

    void getMoviesByCategory(const char* category, Movie result[], int& resultCount) {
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
};

// ============================================
// STACK - Recently watched movies
// ============================================
#define STACK_SIZE 10

class MovieStack {
private:
    Movie stack[STACK_SIZE];
    int top;

public:
    MovieStack() {
        top = -1;
    }

    void push(Movie m) {
        if (top < STACK_SIZE - 1) {
            stack[++top] = m;
        } else {
            for (int i = 0; i < STACK_SIZE - 1; i++) {
                stack[i] = stack[i + 1];
            }
            stack[top] = m;
        }
    }

    void getRecent(Movie result[], int& count) {
        count = 0;
        for (int i = top; i >= 0; i--) {
            result[count++] = stack[i];
        }
    }

    bool isEmpty() {
        return top == -1;
    }
};

// ============================================
// QUEUE - Watch later list
// ============================================
#define QUEUE_SIZE 20

class MovieQueue {
private:
    Movie queue[QUEUE_SIZE];
    int front;
    int rear;
    int count;

public:
    MovieQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    void enqueue(Movie m) {
        if (count < QUEUE_SIZE) {
            rear = (rear + 1) % QUEUE_SIZE;
            queue[rear] = m;
            count++;
        }
    }

    Movie dequeue() {
        Movie m;
        if (count > 0) {
            m = queue[front];
            front = (front + 1) % QUEUE_SIZE;
            count--;
        }
        return m;
    }

    void getAll(Movie result[], int& resultCount) {
        resultCount = 0;
        int idx = front;
        for (int i = 0; i < count; i++) {
            result[resultCount++] = queue[idx];
            idx = (idx + 1) % QUEUE_SIZE;
        }
    }

    bool isEmpty() {
        return count == 0;
    }

    int getCount() {
        return count;
    }
};

// ============================================
// MAX HEAP - Trending movies
// ============================================
#define HEAP_SIZE 50

class MovieHeap {
private:
    Movie heap[HEAP_SIZE];
    int size;

    float getScore(Movie m) {
        return m.getViews() + (m.getRating() * 1000);
    }

    void heapifyUp(int index) {
        if (index == 0) return;

        int parent = (index - 1) / 2;
        if (getScore(heap[index]) > getScore(heap[parent])) {
            Movie temp = heap[index];
            heap[index] = heap[parent];
            heap[parent] = temp;
            heapifyUp(parent);
        }
    }

    void heapifyDown(int index) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && getScore(heap[left]) > getScore(heap[largest])) {
            largest = left;
        }
        if (right < size && getScore(heap[right]) > getScore(heap[largest])) {
            largest = right;
        }

        if (largest != index) {
            Movie temp = heap[index];
            heap[index] = heap[largest];
            heap[largest] = temp;
            heapifyDown(largest);
        }
    }

public:
    MovieHeap() {
        size = 0;
    }

    void insert(Movie m) {
        if (size < HEAP_SIZE) {
            heap[size] = m;
            heapifyUp(size);
            size++;
        }
    }

    void getTopTrending(Movie result[], int n, int& resultCount) {
        resultCount = 0;
        Movie tempHeap[HEAP_SIZE];
        int tempSize = size;
        
        for (int i = 0; i < size; i++) {
            tempHeap[i] = heap[i];
        }

        for (int i = 0; i < n && tempSize > 0; i++) {
            result[resultCount++] = tempHeap[0];
            
            tempHeap[0] = tempHeap[tempSize - 1];
            tempSize--;
            
            int index = 0;
            while (true) {
                int largest = index;
                int left = 2 * index + 1;
                int right = 2 * index + 2;

                if (left < tempSize && getScore(tempHeap[left]) > getScore(tempHeap[largest])) {
                    largest = left;
                }
                if (right < tempSize && getScore(tempHeap[right]) > getScore(tempHeap[largest])) {
                    largest = right;
                }

                if (largest != index) {
                    Movie temp = tempHeap[index];
                    tempHeap[index] = tempHeap[largest];
                    tempHeap[largest] = temp;
                    index = largest;
                } else {
                    break;
                }
            }
        }
    }
};

// ============================================
// GRAPH - Movie similarity
// ============================================
#define MAX_MOVIES 50

class MovieGraph {
private:
    Movie movies[MAX_MOVIES];
    int adjMatrix[MAX_MOVIES][MAX_MOVIES];
    int movieCount;

    int findMovieIndex(const char* name) {
        for (int i = 0; i < movieCount; i++) {
            if (strcmp(movies[i].getName(), name) == 0) {
                return i;
            }
        }
        return -1;
    }

public:
    MovieGraph() {
        movieCount = 0;
        for (int i = 0; i < MAX_MOVIES; i++) {
            for (int j = 0; j < MAX_MOVIES; j++) {
                adjMatrix[i][j] = 0;
            }
        }
    }

    void addMovie(Movie m) {
        if (movieCount < MAX_MOVIES) {
            movies[movieCount] = m;
            movieCount++;
        }
    }

    void buildConnections() {
        for (int i = 0; i < movieCount; i++) {
            for (int j = i + 1; j < movieCount; j++) {
                if (strcmp(movies[i].getCategory(), movies[j].getCategory()) == 0) {
                    adjMatrix[i][j] = 1;
                    adjMatrix[j][i] = 1;
                }
            }
        }
    }

    void getSimilarMovies(const char* movieName, Movie result[], int& resultCount) {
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
};

// ============================================
// RECOMMENDATION SYSTEM - Dummy AI
// ============================================
class RecommendationSystem {
private:
    char watchHistory[100][100];
    int historyCount;
    MovieList* movieList;
    MovieHashTable* hashTable;

public:
    RecommendationSystem(MovieList* ml, MovieHashTable* ht) {
        historyCount = 0;
        movieList = ml;
        hashTable = ht;
    }

    void addToHistory(const char* movieName) {
        if (historyCount < 100) {
            strcpy(watchHistory[historyCount], movieName);
            historyCount++;
        }
    }

    void getMostWatchedCategory(char* resultCategory) {
        char categories[20][50];
        int categoryCount[20] = {0};
        int uniqueCategories = 0;

        MovieNode* temp = movieList->getHead();
        for (int i = 0; i < historyCount; i++) {
            temp = movieList->getHead();
            while (temp != NULL) {
                if (strcmp(temp->movie.getName(), watchHistory[i]) == 0) {
                    bool found = false;
                    for (int j = 0; j < uniqueCategories; j++) {
                        if (strcmp(categories[j], temp->movie.getCategory()) == 0) {
                            categoryCount[j]++;
                            found = true;
                            break;
                        }
                    }
                    if (!found && uniqueCategories < 20) {
                        strcpy(categories[uniqueCategories], temp->movie.getCategory());
                        categoryCount[uniqueCategories] = 1;
                        uniqueCategories++;
                    }
                    break;
                }
                temp = temp->next;
            }
        }

        int maxCount = 0;
        int maxIndex = 0;
        for (int i = 0; i < uniqueCategories; i++) {
            if (categoryCount[i] > maxCount) {
                maxCount = categoryCount[i];
                maxIndex = i;
            }
        }

        if (uniqueCategories > 0) {
            strcpy(resultCategory, categories[maxIndex]);
        } else {
            strcpy(resultCategory, "Action");
        }
    }

    void getRecommendations(Movie result[], int& resultCount) {
        resultCount = 0;
        
        char favCategory[50];
        getMostWatchedCategory(favCategory);

        Movie categoryMovies[30];
        int categoryCount = 0;
        hashTable->getMoviesByCategory(favCategory, categoryMovies, categoryCount);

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
};

// ============================================
// INITIALIZE MOVIES - Hardcoded data
// ============================================
void initializeMovies(MovieList& list, MovieBST& bst, MovieHashTable& hash, 
                      MovieHeap& heap, MovieGraph& graph) {
    
    Movie movies[25];
    
    movies[0].setName("The Dark Knight");
    movies[0].setDescription("Batman fights the Joker in Gotham City");
    movies[0].setCategory("Action");
    movies[0].setRating(9.0);
    movies[0].setViews(15000);
    movies[0].setImagePath("images/dark_knight.jpg");

    movies[1].setName("Inception");
    movies[1].setDescription("A thief enters dreams to steal secrets");
    movies[1].setCategory("Sci-Fi");
    movies[1].setRating(8.8);
    movies[1].setViews(12000);
    movies[1].setImagePath("images/inception.jpg");

    movies[2].setName("The Godfather");
    movies[2].setDescription("The aging patriarch of a crime dynasty");
    movies[2].setCategory("Drama");
    movies[2].setRating(9.2);
    movies[2].setViews(18000);
    movies[2].setImagePath("images/godfather.jpg");

    movies[3].setName("Pulp Fiction");
    movies[3].setDescription("Various interconnected crime stories");
    movies[3].setCategory("Drama");
    movies[3].setRating(8.9);
    movies[3].setViews(14000);
    movies[3].setImagePath("images/pulp_fiction.jpg");

    movies[4].setName("The Matrix");
    movies[4].setDescription("A hacker discovers reality is simulated");
    movies[4].setCategory("Sci-Fi");
    movies[4].setRating(8.7);
    movies[4].setViews(16000);
    movies[4].setImagePath("images/matrix.jpg");

    movies[5].setName("Forrest Gump");
    movies[5].setDescription("Life journey of a simple man");
    movies[5].setCategory("Drama");
    movies[5].setRating(8.8);
    movies[5].setViews(13000);
    movies[5].setImagePath("images/forrest_gump.jpg");

    movies[6].setName("Iron Man");
    movies[6].setDescription("Genius billionaire becomes a superhero");
    movies[6].setCategory("Action");
    movies[6].setRating(7.9);
    movies[6].setViews(11000);
    movies[6].setImagePath("images/iron_man.jpg");

    movies[7].setName("Titanic");
    movies[7].setDescription("Romance on the ill-fated ship");
    movies[7].setCategory("Romance");
    movies[7].setRating(7.8);
    movies[7].setViews(10000);
    movies[7].setImagePath("images/titanic.jpg");

    movies[8].setName("The Avengers");
    movies[8].setDescription("Superheroes team up to save Earth");
    movies[8].setCategory("Action");
    movies[8].setRating(8.0);
    movies[8].setViews(17000);
    movies[8].setImagePath("images/avengers.jpg");

    movies[9].setName("Interstellar");
    movies[9].setDescription("Space exploration to save humanity");
    movies[9].setCategory("Sci-Fi");
    movies[9].setRating(8.6);
    movies[9].setViews(12500);
    movies[9].setImagePath("images/interstellar.jpg");

    movies[10].setName("The Notebook");
    movies[10].setDescription("A love story spanning decades");
    movies[10].setCategory("Romance");
    movies[10].setRating(7.8);
    movies[10].setViews(9000);
    movies[10].setImagePath("images/notebook.jpg");

    movies[11].setName("Fight Club");
    movies[11].setDescription("An insomniac and a soap maker");
    movies[11].setCategory("Drama");
    movies[11].setRating(8.8);
    movies[11].setViews(11500);
    movies[11].setImagePath("images/fight_club.jpg");

    movies[12].setName("Gladiator");
    movies[12].setDescription("A Roman general seeks revenge");
    movies[12].setCategory("Action");
    movies[12].setRating(8.5);
    movies[12].setViews(10500);
    movies[12].setImagePath("images/gladiator.jpg");

    movies[13].setName("The Lion King");
    movies[13].setDescription("A lion prince reclaims his kingdom");
    movies[13].setCategory("Animation");
    movies[13].setRating(8.5);
    movies[13].setViews(14500);
    movies[13].setImagePath("images/lion_king.jpg");

    movies[14].setName("Toy Story");
    movies[14].setDescription("Toys come to life when humans leave");
    movies[14].setCategory("Animation");
    movies[14].setRating(8.3);
    movies[14].setViews(13500);
    movies[14].setImagePath("images/toy_story.jpg");

    movies[15].setName("Avatar");
    movies[15].setDescription("A marine on an alien planet");
    movies[15].setCategory("Sci-Fi");
    movies[15].setRating(7.8);
    movies[15].setViews(19000);
    movies[15].setImagePath("images/avatar.jpg");

    movies[16].setName("Shawshank Redemption");
    movies[16].setDescription("Hope and friendship in prison");
    movies[16].setCategory("Drama");
    movies[16].setRating(9.3);
    movies[16].setViews(20000);
    movies[16].setImagePath("images/shawshank.jpg");

    movies[17].setName("Spider-Man");
    movies[17].setDescription("A teenager becomes a web-slinging hero");
    movies[17].setCategory("Action");
    movies[17].setRating(7.3);
    movies[17].setViews(9500);
    movies[17].setImagePath("images/spiderman.jpg");

    movies[18].setName("Finding Nemo");
    movies[18].setDescription("A father fish searches for his son");
    movies[18].setCategory("Animation");
    movies[18].setRating(8.1);
    movies[18].setViews(12000);
    movies[18].setImagePath("images/finding_nemo.jpg");

    movies[19].setName("The Terminator");
    movies[19].setDescription("A cyborg assassin from the future");
    movies[19].setCategory("Sci-Fi");
    movies[19].setRating(8.0);
    movies[19].setViews(11000);
    movies[19].setImagePath("images/terminator.jpg");

    movies[20].setName("Casablanca");
    movies[20].setDescription("Romance during World War II");
    movies[20].setCategory("Romance");
    movies[20].setRating(8.5);
    movies[20].setViews(8000);
    movies[20].setImagePath("images/casablanca.jpg");

    movies[21].setName("Mad Max Fury Road");
    movies[21].setDescription("Post-apocalyptic action adventure");
    movies[21].setCategory("Action");
    movies[21].setRating(8.1);
    movies[21].setViews(10000);
    movies[21].setImagePath("images/mad_max.jpg");

    movies[22].setName("Frozen");
    movies[22].setDescription("Two sisters and magical ice powers");
    movies[22].setCategory("Animation");
    movies[22].setRating(7.4);
    movies[22].setViews(15500);
    movies[22].setImagePath("images/frozen.jpg");

    movies[23].setName("Pride and Prejudice");
    movies[23].setDescription("Classic romantic drama");
    movies[23].setCategory("Romance");
    movies[23].setRating(7.8);
    movies[23].setViews(7500);
    movies[23].setImagePath("images/pride_prejudice.jpg");

    movies[24].setName("Goodfellas");
    movies[24].setDescription("The story of a mobster");
    movies[24].setCategory("Drama");
    movies[24].setRating(8.7);
    movies[24].setViews(9500);
    movies[24].setImagePath("images/goodfellas.jpg");

    for (int i = 0; i < 25; i++) {
        list.insertMovie(movies[i]);
        bst.insert(movies[i]);
        hash.insert(movies[i]);
        heap.insert(movies[i]);
        graph.addMovie(movies[i]);
    }

    graph.buildConnections();

    cout << "Loaded 25 movies into system!" << endl;
}

// ============================================
// HELPER FUNCTION - Get color for categories
// ============================================
sf::Color getCategoryColor(const char* category) {
    if (strcmp(category, "Action") == 0) return sf::Color(220, 50, 50);
    if (strcmp(category, "Drama") == 0) return sf::Color(80, 80, 180);
    if (strcmp(category, "Sci-Fi") == 0) return sf::Color(100, 200, 100);
    if (strcmp(category, "Romance") == 0) return sf::Color(255, 100, 150);
    if (strcmp(category, "Animation") == 0) return sf::Color(255, 200, 50);
    return sf::Color(128, 128, 128);
}

// ============================================
// MAIN FUNCTION - Netflix-Style GUI with Images
// ============================================
int main() {
    cout << "=== Program Started ===" << endl;
    cout << "Initializing data structures..." << endl;

    // Initialize all data structures
    MovieList movieList;
    MovieBST movieBST;
    MovieHashTable movieHash;
    MovieStack recentlyWatched;
    MovieQueue watchLater;
    MovieHeap trendingHeap;
    MovieGraph movieGraph;
    RecommendationSystem recommendationSystem(&movieList, &movieHash);

    // Load movies
    initializeMovies(movieList, movieBST, movieHash, trendingHeap, movieGraph);

    // Initialize image cache
    cout << "\nLoading movie images..." << endl;
    ImageCache imageCache;

    // SFML Window
    sf::RenderWindow window(sf::VideoMode({1400u, 800u}), "Netflix-Style Movie Streaming");

    // Load font
    sf::Font font;
    if (!font.openFromFile("DejaVuSans.ttf")) {
        cout << "Error loading font! Make sure DejaVuSans.ttf is in the same folder." << endl;
        return -1;
    }

    cout << "Font loaded successfully!" << endl;
    cout << "\n✅ System ready! Opening window...\n" << endl;

    // Current screen
    enum Screen { HOME, ALL_MOVIES, CATEGORY, WATCH_LATER, WATCH_HISTORY, SEARCH, MOVIE_DETAIL };
    Screen currentScreen = HOME;

    // Selected movie for detail view
    Movie selectedMovie;
    char selectedCategory[50] = "Action";

    // Display arrays
    Movie displayMovies[50];
    int displayCount = 0;

    // Scrolling
    int scrollOffset = 0;

    // Search functionality
    char searchText[100] = "";
    int searchTextLength = 0;
    bool searchActive = false;

    while (window.isOpen()) {
        // SFML 3.0.2 Event Handling
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Text input for search
            if (auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                if (searchActive) {
                    if (textEntered->unicode == 8) {
                        if (searchTextLength > 0) {
                            searchText[--searchTextLength] = '\0';
                        }
                    } else if (textEntered->unicode == 13) {
                        if (searchTextLength > 0) {
                            currentScreen = SEARCH;
                            movieBST.searchPartial(searchText, displayMovies, displayCount, 20);
                            scrollOffset = 0;
                        }
                    } else if (textEntered->unicode < 128 && searchTextLength < 99) {
                        searchText[searchTextLength++] = static_cast<char>(textEntered->unicode);
                        searchText[searchTextLength] = '\0';
                    }
                }
            }

            // Mouse button pressed
            if (auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                int mouseX = mousePressed->position.x;
                int mouseY = mousePressed->position.y;

                // Top navigation bar clicks
                if (mouseY >= 10 && mouseY <= 50) {
                    if (mouseX >= 20 && mouseX <= 100) {
                        currentScreen = HOME;
                        scrollOffset = 0;
                    } else if (mouseX >= 120 && mouseX <= 240) {
                        currentScreen = ALL_MOVIES;
                        scrollOffset = 0;
                    } else if (mouseX >= 260 && mouseX <= 380) {
                        currentScreen = CATEGORY;
                        scrollOffset = 0;
                    } else if (mouseX >= 400 && mouseX <= 540) {
                        currentScreen = WATCH_LATER;
                        scrollOffset = 0;
                    } else if (mouseX >= 560 && mouseX <= 710) {
                        currentScreen = WATCH_HISTORY;
                        scrollOffset = 0;
                    }
                }

                // Search bar click
                if (mouseX >= 1000 && mouseX <= 1350 && mouseY >= 15 && mouseY <= 45) {
                    searchActive = true;
                } else {
                    searchActive = false;
                }

                // Movie tile clicks on home page
                if (currentScreen == HOME) {
                    // Trending section (row 1)
                    if (mouseY >= 120 && mouseY <= 300) {
                        int col = (mouseX - 20) / 220;
                        if (col >= 0 && col < 6) {
                            Movie trending[10];
                            int trendingCount = 0;
                            trendingHeap.getTopTrending(trending, 10, trendingCount);
                            if (col < trendingCount) {
                                selectedMovie = trending[col];
                                currentScreen = MOVIE_DETAIL;
                            }
                        }
                    }
                    // Recommended section (row 2)
                    else if (mouseY >= 350 && mouseY <= 530) {
                        int col = (mouseX - 20) / 220;
                        if (col >= 0 && col < 6) {
                            Movie recommended[10];
                            int recCount = 0;
                            recommendationSystem.getRecommendations(recommended, recCount);
                            if (col < recCount) {
                                selectedMovie = recommended[col];
                                currentScreen = MOVIE_DETAIL;
                            }
                        }
                    }
                    // Continue watching section (row 3)
                    else if (mouseY >= 580 && mouseY <= 760) {
                        int col = (mouseX - 20) / 220;
                        if (col >= 0 && col < 6) {
                            Movie recent[10];
                            int recentCount = 0;
                            recentlyWatched.getRecent(recent, recentCount);
                            if (col < recentCount) {
                                selectedMovie = recent[col];
                                currentScreen = MOVIE_DETAIL;
                            }
                        }
                    }
                }
                // Movie clicks in list views
                else if (currentScreen != MOVIE_DETAIL) {
                    if (mouseX >= 20 && mouseX <= 1380 && mouseY >= 120 && mouseY <= 750) {
                        int clickedIndex = (mouseY - 120) / 80 + scrollOffset;
                        if (clickedIndex < displayCount) {
                            selectedMovie = displayMovies[clickedIndex];
                            currentScreen = MOVIE_DETAIL;
                        }
                    }
                }
                // Movie detail screen buttons
                else if (currentScreen == MOVIE_DETAIL) {
                    if (mouseX >= 50 && mouseX <= 150 && mouseY >= 700 && mouseY <= 740) {
                        currentScreen = HOME;
                    }
                    else if (mouseX >= 200 && mouseX <= 350 && mouseY >= 700 && mouseY <= 740) {
                        // Watch Now button - increment views in the main list
                        movieList.incrementMovieViews(selectedMovie.getName());
                        // Update the selected movie's view count for display
                        MovieNode* temp = movieList.getHead();
                        while (temp != NULL) {
                            if (strcmp(temp->movie.getName(), selectedMovie.getName()) == 0) {
                                selectedMovie = temp->movie;
                                break;
                            }
                            temp = temp->next;
                        }
                        recentlyWatched.push(selectedMovie);
                        recommendationSystem.addToHistory(selectedMovie.getName());
                        cout << "✅ Watching: " << selectedMovie.getName() << endl;
                    }
                    else if (mouseX >= 400 && mouseX <= 600 && mouseY >= 700 && mouseY <= 740) {
                        watchLater.enqueue(selectedMovie);
                        cout << "Added to watch later: " << selectedMovie.getName() << endl;
                    }
                }
            }

            // Mouse wheel scrolling
            if (auto* mouseWheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                if (mouseWheel->delta > 0) {
                    scrollOffset = (scrollOffset > 0) ? scrollOffset - 1 : 0;
                } else {
                    scrollOffset++;
                }
            }
        }

        // Clear window
        window.clear(sf::Color(20, 20, 30));

        // ============================================
        // TOP NAVIGATION BAR (Always visible)
        // ============================================
        sf::RectangleShape navBar({1400.f, 60.f});
        navBar.setPosition({0.f, 0.f});
        navBar.setFillColor(sf::Color(10, 10, 20));
        window.draw(navBar);

        sf::Text logo(font);
        logo.setString("MOVFLIX");
        logo.setCharacterSize(24);
        logo.setFillColor(sf::Color::Red);
        logo.setPosition({20.f, 15.f});
        window.draw(logo);

        const char* navLabels[] = {"Home", "All Movies", "Categories", "Watch Later", "Watch History"};
        int navX = 120;
        for (int i = 0; i < 5; i++) {
            sf::Text navButton(font);
            navButton.setString(navLabels[i]);
            navButton.setCharacterSize(16);
            navButton.setFillColor(sf::Color::White);
            navButton.setPosition({(float)navX, 20.f});
            window.draw(navButton);
            navX += (i == 1 || i == 2) ? 120 : 140;
        }

        // Search bar
        sf::RectangleShape searchBar({350.f, 30.f});
        searchBar.setPosition({1000.f, 15.f});
        searchBar.setFillColor(searchActive ? sf::Color(60, 60, 80) : sf::Color(40, 40, 60));
        searchBar.setOutlineThickness(2.f);
        searchBar.setOutlineColor(searchActive ? sf::Color::Yellow : sf::Color(80, 80, 100));
        window.draw(searchBar);

        sf::Text searchPlaceholder(font);
        if (searchTextLength == 0) {
            searchPlaceholder.setString("Search movies... (Press Enter)");
            searchPlaceholder.setFillColor(sf::Color(120, 120, 140));
        } else {
            searchPlaceholder.setString(searchText);
            searchPlaceholder.setFillColor(sf::Color::White);
        }
        searchPlaceholder.setCharacterSize(14);
        searchPlaceholder.setPosition({1010.f, 22.f});
        window.draw(searchPlaceholder);

        // ============================================
        // SCREEN CONTENT
        // ============================================
        
        if (currentScreen == HOME) {
            // Section 1: Trending Movies
            sf::Text trendingTitle(font);
            trendingTitle.setString("Trending Now");
            trendingTitle.setCharacterSize(22);
            trendingTitle.setFillColor(sf::Color::White);
            trendingTitle.setPosition({20.f, 80.f});
            window.draw(trendingTitle);

            Movie trending[10];
            int trendingCount = 0;
            trendingHeap.getTopTrending(trending, 6, trendingCount);

            for (int i = 0; i < trendingCount && i < 6; i++) {
                // Load and display image
                sf::Texture* texture = imageCache.loadTexture(trending[i].getImagePath());
                sf::Sprite sprite(*texture);
                sprite.setPosition({20.f + i * 220.f, 120.f});
                
                // Scale image to fit tile
                sf::Vector2u texSize = texture->getSize();
                sprite.setScale({200.f / texSize.x, 160.f / texSize.y});
                window.draw(sprite);

                // Movie info overlay
                sf::RectangleShape overlay({200.f, 40.f});
                overlay.setPosition({20.f + i * 220.f, 240.f});
                overlay.setFillColor(sf::Color(0, 0, 0, 180));
                window.draw(overlay);

                sf::Text movieName(font);
                string truncatedName = trending[i].getName();
                if (truncatedName.length() > 18) {
                    truncatedName = truncatedName.substr(0, 15) + "...";
                }
                movieName.setString(truncatedName);
                movieName.setCharacterSize(13);
                movieName.setFillColor(sf::Color::White);
                movieName.setPosition({25.f + i * 220.f, 245.f});
                window.draw(movieName);

                sf::Text movieRating(font);
                char ratingStr[20];
                sprintf(ratingStr, "%.1f/10", trending[i].getRating());
                movieRating.setString(ratingStr);
                movieRating.setCharacterSize(11);
                movieRating.setFillColor(sf::Color::Yellow);
                movieRating.setPosition({25.f + i * 220.f, 263.f});
                window.draw(movieRating);
            }

            // Section 2: Recommended for You
            sf::Text recommendedTitle(font);
            recommendedTitle.setString("Recommended for You");
            recommendedTitle.setCharacterSize(22);
            recommendedTitle.setFillColor(sf::Color::White);
            recommendedTitle.setPosition({20.f, 310.f});
            window.draw(recommendedTitle);

            Movie recommended[10];
            int recCount = 0;
            recommendationSystem.getRecommendations(recommended, recCount);

            if (recCount == 0) {
                sf::Text emptyText(font);
                emptyText.setString("Watch some movies to get personalized recommendations!");
                emptyText.setCharacterSize(16);
                emptyText.setFillColor(sf::Color(150, 150, 150));
                emptyText.setPosition({20.f, 350.f});
                window.draw(emptyText);
            } else {
                for (int i = 0; i < recCount && i < 6; i++) {
                    sf::Texture* texture = imageCache.loadTexture(recommended[i].getImagePath());
                    sf::Sprite sprite(*texture);
                    sprite.setPosition({20.f + i * 220.f, 350.f});
                    
                    sf::Vector2u texSize = texture->getSize();
                    sprite.setScale({200.f / texSize.x, 160.f / texSize.y});
                    window.draw(sprite);

                    sf::RectangleShape overlay({200.f, 40.f});
                    overlay.setPosition({20.f + i * 220.f, 470.f});
                    overlay.setFillColor(sf::Color(0, 0, 0, 180));
                    window.draw(overlay);

                    sf::Text movieName(font);
                    string truncatedName = recommended[i].getName();
                    if (truncatedName.length() > 18) {
                        truncatedName = truncatedName.substr(0, 15) + "...";
                    }
                    movieName.setString(truncatedName);
                    movieName.setCharacterSize(13);
                    movieName.setFillColor(sf::Color::White);
                    movieName.setPosition({25.f + i * 220.f, 475.f});
                    window.draw(movieName);

                    sf::Text movieRating(font);
                    char ratingStr[20];
                    sprintf(ratingStr, "%.1f/10", recommended[i].getRating());
                    movieRating.setString(ratingStr);
                    movieRating.setCharacterSize(11);
                    movieRating.setFillColor(sf::Color::Yellow);
                    movieRating.setPosition({25.f + i * 220.f, 493.f});
                    window.draw(movieRating);
                }
            }

            // Section 3: Continue Watching
            sf::Text continueTitle(font);
            continueTitle.setString("Continue Watching");
            continueTitle.setCharacterSize(22);
            continueTitle.setFillColor(sf::Color::White);
            continueTitle.setPosition({20.f, 540.f});
            window.draw(continueTitle);

            Movie recent[10];
            int recentCount = 0;
            recentlyWatched.getRecent(recent, recentCount);

            if (recentCount == 0) {
                sf::Text emptyText(font);
                emptyText.setString("No recently watched movies");
                emptyText.setCharacterSize(16);
                emptyText.setFillColor(sf::Color(150, 150, 150));
                emptyText.setPosition({20.f, 580.f});
                window.draw(emptyText);
            } else {
                for (int i = 0; i < recentCount && i < 6; i++) {
                    sf::Texture* texture = imageCache.loadTexture(recent[i].getImagePath());
                    sf::Sprite sprite(*texture);
                    sprite.setPosition({20.f + i * 220.f, 580.f});
                    
                    sf::Vector2u texSize = texture->getSize();
                    sprite.setScale({200.f / texSize.x, 160.f / texSize.y});
                    window.draw(sprite);

                    sf::RectangleShape overlay({200.f, 30.f});
                    overlay.setPosition({20.f + i * 220.f, 710.f});
                    overlay.setFillColor(sf::Color(0, 0, 0, 180));
                    window.draw(overlay);

                    sf::Text movieName(font);
                    string truncatedName = recent[i].getName();
                    if (truncatedName.length() > 18) {
                        truncatedName = truncatedName.substr(0, 15) + "...";
                    }
                    movieName.setString(truncatedName);
                    movieName.setCharacterSize(12);
                    movieName.setFillColor(sf::Color::White);
                    movieName.setPosition({25.f + i * 220.f, 716.f});
                    window.draw(movieName);
                }
            }
        }
        else if (currentScreen == ALL_MOVIES) {
            MovieNode* temp = movieList.getHead();
            displayCount = 0;
            while (temp != NULL) {
                displayMovies[displayCount++] = temp->movie;
                temp = temp->next;
            }

            sf::Text screenTitle(font);
            screenTitle.setString("All Movies");
            screenTitle.setCharacterSize(26);
            screenTitle.setFillColor(sf::Color::Yellow);
            screenTitle.setPosition({20.f, 80.f});
            window.draw(screenTitle);

            int yPos = 120;
            for (int i = scrollOffset; i < displayCount && i < scrollOffset + 8; i++) {
                sf::RectangleShape movieBox({1360.f, 70.f});
                movieBox.setPosition({20.f, (float)yPos});
                movieBox.setFillColor(sf::Color(40, 40, 60));
                window.draw(movieBox);

                // Small thumbnail
                sf::Texture* texture = imageCache.loadTexture(displayMovies[i].getImagePath());
                sf::Sprite sprite(*texture);
                sprite.setPosition({25.f, (float)(yPos + 5)});
                sf::Vector2u texSize = texture->getSize();
                sprite.setScale({50.f / texSize.x, 60.f / texSize.y});
                window.draw(sprite);

                sf::Text movieText(font);
                char info[300];
                sprintf(info, "%s - %s (%.1f/10) - %d views", 
                       displayMovies[i].getName(), 
                       displayMovies[i].getCategory(),
                       displayMovies[i].getRating(),
                       displayMovies[i].getViews());
                movieText.setString(info);
                movieText.setCharacterSize(16);
                movieText.setFillColor(sf::Color::White);
                movieText.setPosition({90.f, (float)(yPos + 15)});
                window.draw(movieText);

                yPos += 80;
            }
        }
        else if (currentScreen == CATEGORY) {
            movieHash.getMoviesByCategory(selectedCategory, displayMovies, displayCount);

            sf::Text screenTitle(font);
            char titleText[100];
            sprintf(titleText, "Category: %s", selectedCategory);
            screenTitle.setString(titleText);
            screenTitle.setCharacterSize(26);
            screenTitle.setFillColor(sf::Color::Yellow);
            screenTitle.setPosition({20.f, 80.f});
            window.draw(screenTitle);

            int yPos = 120;
            for (int i = scrollOffset; i < displayCount && i < scrollOffset + 8; i++) {
                sf::RectangleShape movieBox({1360.f, 70.f});
                movieBox.setPosition({20.f, (float)yPos});
                movieBox.setFillColor(sf::Color(40, 40, 60));
                window.draw(movieBox);

                sf::Texture* texture = imageCache.loadTexture(displayMovies[i].getImagePath());
                sf::Sprite sprite(*texture);
                sprite.setPosition({25.f, (float)(yPos + 5)});
                sf::Vector2u texSize = texture->getSize();
                sprite.setScale({50.f / texSize.x, 60.f / texSize.y});
                window.draw(sprite);

                sf::Text movieText(font);
                char info[300];
                sprintf(info, "%s (%.1f/10) - %d views", 
                       displayMovies[i].getName(), 
                       displayMovies[i].getRating(),
                       displayMovies[i].getViews());
                movieText.setString(info);
                movieText.setCharacterSize(16);
                movieText.setFillColor(sf::Color::White);
                movieText.setPosition({90.f, (float)(yPos + 15)});
                window.draw(movieText);

                yPos += 80;
            }
        }
        else if (currentScreen == WATCH_LATER) {
            watchLater.getAll(displayMovies, displayCount);

            sf::Text screenTitle(font);
            screenTitle.setString("Watch Later Queue");
            screenTitle.setCharacterSize(26);
            screenTitle.setFillColor(sf::Color::Yellow);
            screenTitle.setPosition({20.f, 80.f});
            window.draw(screenTitle);

            if (displayCount == 0) {
                sf::Text emptyText(font);
                emptyText.setString("No movies in watch later list");
                emptyText.setCharacterSize(20);
                emptyText.setFillColor(sf::Color::White);
                emptyText.setPosition({20.f, 150.f});
                window.draw(emptyText);
            } else {
                int yPos = 120;
                for (int i = scrollOffset; i < displayCount && i < scrollOffset + 8; i++) {
                    sf::RectangleShape movieBox({1360.f, 70.f});
                    movieBox.setPosition({20.f, (float)yPos});
                    movieBox.setFillColor(sf::Color(40, 40, 60));
                    window.draw(movieBox);

                    sf::Texture* texture = imageCache.loadTexture(displayMovies[i].getImagePath());
                    sf::Sprite sprite(*texture);
                    sprite.setPosition({25.f, (float)(yPos + 5)});
                    sf::Vector2u texSize = texture->getSize();
                    sprite.setScale({50.f / texSize.x, 60.f / texSize.y});
                    window.draw(sprite);

                    sf::Text movieText(font);
                    char info[300];
                    sprintf(info, "%s - %s (%.1f/10)", 
                           displayMovies[i].getName(), 
                           displayMovies[i].getCategory(),
                           displayMovies[i].getRating());
                    movieText.setString(info);
                    movieText.setCharacterSize(16);
                    movieText.setFillColor(sf::Color::White);
                    movieText.setPosition({90.f, (float)(yPos + 15)});
                    window.draw(movieText);

                    yPos += 80;
                }
            }
        }
        else if (currentScreen == WATCH_HISTORY) {
            recentlyWatched.getRecent(displayMovies, displayCount);

            sf::Text screenTitle(font);
            screenTitle.setString("Watch History (Recently Watched)");
            screenTitle.setCharacterSize(26);
            screenTitle.setFillColor(sf::Color::Yellow);
            screenTitle.setPosition({20.f, 80.f});
            window.draw(screenTitle);

            if (displayCount == 0) {
                sf::Text emptyText(font);
                emptyText.setString("No watch history yet - watch some movies!");
                emptyText.setCharacterSize(20);
                emptyText.setFillColor(sf::Color::White);
                emptyText.setPosition({20.f, 150.f});
                window.draw(emptyText);
            } else {
                int yPos = 120;
                for (int i = scrollOffset; i < displayCount && i < scrollOffset + 8; i++) {
                    sf::RectangleShape movieBox({1360.f, 70.f});
                    movieBox.setPosition({20.f, (float)yPos});
                    movieBox.setFillColor(sf::Color(40, 40, 60));
                    window.draw(movieBox);

                    sf::Texture* texture = imageCache.loadTexture(displayMovies[i].getImagePath());
                    sf::Sprite sprite(*texture);
                    sprite.setPosition({25.f, (float)(yPos + 5)});
                    sf::Vector2u texSize = texture->getSize();
                    sprite.setScale({50.f / texSize.x, 60.f / texSize.y});
                    window.draw(sprite);

                    sf::Text movieText(font);
                    char info[300];
                    sprintf(info, "#%d: %s - %s (%.1f/10)", 
                           i + 1,
                           displayMovies[i].getName(), 
                           displayMovies[i].getCategory(),
                           displayMovies[i].getRating());
                    movieText.setString(info);
                    movieText.setCharacterSize(16);
                    movieText.setFillColor(sf::Color::White);
                    movieText.setPosition({90.f, (float)(yPos + 15)});
                    window.draw(movieText);

                    yPos += 80;
                }
            }
        }
        else if (currentScreen == SEARCH) {
            sf::Text screenTitle(font);
            char titleText[150];
            sprintf(titleText, "Search Results for: %s", searchText);
            screenTitle.setString(titleText);
            screenTitle.setCharacterSize(26);
            screenTitle.setFillColor(sf::Color::Yellow);
            screenTitle.setPosition({20.f, 80.f});
            window.draw(screenTitle);

            if (displayCount == 0) {
                sf::Text emptyText(font);
                emptyText.setString("No movies found. Try another search.");
                emptyText.setCharacterSize(20);
                emptyText.setFillColor(sf::Color::White);
                emptyText.setPosition({20.f, 150.f});
                window.draw(emptyText);
            } else {
                int yPos = 120;
                for (int i = scrollOffset; i < displayCount && i < scrollOffset + 8; i++) {
                    sf::RectangleShape movieBox({1360.f, 70.f});
                    movieBox.setPosition({20.f, (float)yPos});
                    movieBox.setFillColor(sf::Color(40, 40, 60));
                    window.draw(movieBox);

                    sf::Texture* texture = imageCache.loadTexture(displayMovies[i].getImagePath());
                    sf::Sprite sprite(*texture);
                    sprite.setPosition({25.f, (float)(yPos + 5)});
                    sf::Vector2u texSize = texture->getSize();
                    sprite.setScale({50.f / texSize.x, 60.f / texSize.y});
                    window.draw(sprite);

                    sf::Text movieText(font);
                    char info[300];
                    sprintf(info, "%s - %s (%.1f/10) - %d views", 
                           displayMovies[i].getName(), 
                           displayMovies[i].getCategory(),
                           displayMovies[i].getRating(),
                           displayMovies[i].getViews());
                    movieText.setString(info);
                    movieText.setCharacterSize(16);
                    movieText.setFillColor(sf::Color::White);
                    movieText.setPosition({90.f, (float)(yPos + 15)});
                    window.draw(movieText);

                    yPos += 80;
                }
            }
        }
        else if (currentScreen == MOVIE_DETAIL) {
            sf::Text movieTitle(font);
            movieTitle.setString(selectedMovie.getName());
            movieTitle.setCharacterSize(36);
            movieTitle.setFillColor(sf::Color::Yellow);
            movieTitle.setPosition({50.f, 100.f});
            window.draw(movieTitle);

            sf::Text info(font);
            char infoText[600];
            sprintf(infoText, "Category: %s\nRating: %.1f/10\nViews: %d\n\nDescription:\n%s",
                   selectedMovie.getCategory(),
                   selectedMovie.getRating(),
                   selectedMovie.getViews(),
                   selectedMovie.getDescription());
            info.setString(infoText);
            info.setCharacterSize(18);
            info.setFillColor(sf::Color::White);
            info.setPosition({50.f, 170.f});
            window.draw(info);

            // Large movie poster
            sf::Texture* texture = imageCache.loadTexture(selectedMovie.getImagePath());
            sf::Sprite posterSprite(*texture);
            posterSprite.setPosition({900.f, 100.f});
            sf::Vector2u texSize = texture->getSize();
            posterSprite.setScale({350.f / texSize.x, 480.f / texSize.y});
            window.draw(posterSprite);

            // Poster border
            sf::RectangleShape posterBorder({350.f, 480.f});
            posterBorder.setPosition({900.f, 100.f});
            posterBorder.setFillColor(sf::Color::Transparent);
            posterBorder.setOutlineThickness(4.f);
            posterBorder.setOutlineColor(sf::Color::White);
            window.draw(posterBorder);

            // Buttons
            sf::RectangleShape backBtn({100.f, 40.f});
            backBtn.setPosition({50.f, 700.f});
            backBtn.setFillColor(sf::Color(200, 50, 50));
            window.draw(backBtn);

            sf::Text backText(font);
            backText.setString("Back");
            backText.setCharacterSize(18);
            backText.setFillColor(sf::Color::White);
            backText.setPosition({70.f, 708.f});
            window.draw(backText);

            sf::RectangleShape watchBtn({150.f, 40.f});
            watchBtn.setPosition({200.f, 700.f});
            watchBtn.setFillColor(sf::Color(50, 200, 50));
            window.draw(watchBtn);

            sf::Text watchText(font);
            watchText.setString("Watch Now");
            watchText.setCharacterSize(18);
            watchText.setFillColor(sf::Color::White);
            watchText.setPosition({220.f, 708.f});
            window.draw(watchText);

            sf::RectangleShape laterBtn({200.f, 40.f});
            laterBtn.setPosition({400.f, 700.f});
            laterBtn.setFillColor(sf::Color(50, 100, 200));
            window.draw(laterBtn);

            sf::Text laterText(font);
            laterText.setString("Add to Watch Later");
            laterText.setCharacterSize(18);
            laterText.setFillColor(sf::Color::White);
            laterText.setPosition({410.f, 708.f});
            window.draw(laterText);
        }

        window.display();
    }
    
    cout << "Program ended successfully!" << endl;
    return 0;
}