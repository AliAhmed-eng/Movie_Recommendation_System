# 🎬 Netflix-Style Movie Streaming System
## DSA Semester Project

A complete **Movie Streaming and Recommendation System** built with C++ and SFML GUI, implementing **7 major Data Structures** from scratch.

---

## 📋 Table of Contents

1. [Project Overview](#project-overview)
2. [Features](#features)
3. [Data Structures Implemented](#data-structures-implemented)
4. [Technology Stack](#technology-stack)
5. [Installation & Setup](#installation--setup)
6. [Compilation Instructions](#compilation-instructions)
7. [How to Use](#how-to-use)
8. [Project Structure](#project-structure)

---

## 🎯 Project Overview

This project is a **fully functional movie streaming platform** with a Netflix-inspired user interface. It demonstrates the practical application of various data structures in a real-world scenario.

**Key Statistics:**
- **25 pre-loaded movies** across 5 categories
- **7 data structures** implemented from scratch
- **~1,600 lines** of well-documented C++ code
- **Real movie posters** from TMDb/OMDb
- **Smart AI recommendations** based on watch history

---

## ✨ Features

### 🏠 Netflix-Style Homepage
- **Trending Now**: Top 6 trending movies (Max Heap)
- **Recommended for You**: Personalized AI suggestions
- **Continue Watching**: Recently watched movies (Stack)

### 🔍 Search System
- Real-time search with partial name matching
- Case-insensitive using Binary Search Tree
- Instant results display

### 📊 Browse & Filter
- All Movies with thumbnails
- Category-based browsing (Hash Table)
- Trending movies ranked by views + rating

### 🎥 Movie Features
- Large poster display with details
- Watch Now (increments views, adds to history)
- Add to Watch Later queue
- View counter system

---

## 🗂️ Data Structures Implemented

### 1. Doubly Linked List (MovieList)
**Purpose**: Store all movies
**Time**: Insert O(1), Search O(n)

### 2. Binary Search Tree (MovieBST)  
**Purpose**: Fast movie search by name
**Time**: Search O(log n) average

### 3. Hash Table (MovieHashTable)
**Purpose**: Category-wise organization
**Time**: Access O(1) average

### 4. Stack (MovieStack)
**Purpose**: Watch history (LIFO)
**Time**: Push/Pop O(1)

### 5. Queue (MovieQueue)
**Purpose**: Watch Later list (FIFO)
**Time**: Enqueue/Dequeue O(1)

### 6. Max Heap (MovieHeap)
**Purpose**: Trending movies
**Time**: Insert/Extract O(log n)

### 7. Graph (MovieGraph)
**Purpose**: Movie similarity relationships
**Time**: Find similar O(n)

---

## 🛠️ Technology Stack

- **Language**: C++ (C++11+)
- **GUI**: SFML 3.0.2
- **Compiler**: GCC/MinGW
- **Platform**: Windows / Linux / macOS
- **No STL**: All data structures custom-built

---

## 📦 Installation & Setup

### Step 1: Install SFML

**Windows (MSYS2):**
```bash
pacman -S mingw-w64-ucrt-x86_64-sfml
```

**Linux:**
```bash
sudo apt-get install libsfml-dev
```

**macOS:**
```bash
brew install sfml
```

### Step 2: Download Movie Posters

```bash
pip install requests
python download_movie_posters_tmdb.py
```

### Step 3: Add Font

Place `DejaVuSans.ttf` in project directory

---

## 🔨 Compilation Instructions

**Windows (MSYS2):**
```bash
g++ NetflixStyle_WithRealImages_FINAL.cpp -o MovieSystem \
    -lsfml-graphics -lsfml-window -lsfml-system

./MovieSystem.exe
```

**Linux:**
```bash
g++ NetflixStyle_WithRealImages_FINAL.cpp -o MovieSystem \
    -lsfml-graphics -lsfml-window -lsfml-system

./MovieSystem
```

---

## 🎮 How to Use

### Navigation
- **Top Menu**: Home | All Movies | Categories | Watch Later | Watch History
- **Search Bar**: Top-right corner, type and press Enter

### Watching Movies
1. Click any movie tile
2. View details page
3. Click "Watch Now" → increments views, adds to history
4. Click "Add to Watch Later" → saves to queue

---

## 📁 Project Structure

```
movie-streaming-system/
├── NetflixStyle_WithRealImages_FINAL.cpp
├── DejaVuSans.ttf
├── images/
│   ├── dark_knight.jpg
│   ├── inception.jpg
│   └── ... (23 more)
├── download_movie_posters_tmdb.py
├── README.md
├── CODE_DESCRIPTION.md
└── VIVA_PREPARATION.md
```

---

## 🐛 Troubleshooting

**Font not found**: Ensure `DejaVuSans.ttf` is in project directory

**Images not loading**: Check `images/` folder has all 25 posters

**SFML not found**: Install SFML (see installation steps)

---

## 📊 Performance Metrics

| Operation | Time Complexity |
|-----------|-----------------|
| Add Movie | O(1) |
| Search | O(log n) |
| Category Access | O(1) |
| Trending Top K | O(k log n) |
| Recommendations | O(h + c) |

---

## 🚀 Future Enhancements

- Database integration
- User profiles
- Rating system
- Video trailers
- Social sharing

---

## 👥 Contributors

**Your Name**
- Course: Data Structures & Algorithms
- Semester: [Your Semester]
- University: [Your University]

---

## 📄 License

MIT License - Free to use for educational purposes

---

**Made with ❤️ and ☕**

**Version**: 1.0.0 | **Status**: ✅ Production Ready
