# 🎵 MP3 Tag Reader and Editor

## 📌 Description
The MP3 Tag Reader and Editor is a C programming project that allows users to read, display, and edit ID3 metadata from MP3 audio files.

It uses file handling concepts to access MP3 files in binary mode and provides options to view and modify individual tags.

## ✨ Features

### 1. View MP3 Tags
- Displays ID3 version.
- Reads Title.
- Reads Artist.
- Reads Album.
- Reads Year.
- Reads Genre.
- Reads Comment.

### 2. Edit MP3 Tags
Allows users to modify:
- Title
- Artist
- Album
- Year
- Genre
- Comment

## 🛠️ Technologies Used
- C Programming
- File Handling
- Pointers
- String Handling
- ID3 Metadata
- Binary File Operations

## 📂 Project Structure

```text
MP3-Project/
│
├── main.c
├── view.c
├── view.h
├── edit.c
├── edit.h
└── Sample.mp3
```

## ⚙️ Compilation

Compile the project using GCC:

```bash
gcc main.c view.c edit.c -o a.out
```

## ▶️ How to Run

### View All MP3 Tags

```bash
./a.out -v Sample.mp3
```

### Edit MP3 Tags

**Edit Title**
```bash
./a.out -e -t Sample.mp3
```

**Edit Artist**
```bash
./a.out -e -A Sample.mp3
```

**Edit Album**
```bash
./a.out -e -a Sample.mp3
```

**Edit Year**
```bash
./a.out -e -y Sample.mp3
```

**Edit Genre**
```bash
./a.out -e -c Sample.mp3
```

**Edit Comment**
```bash
./a.out -e -C Sample.mp3
```

## 📚 Concepts Learned
- File handling in C.
- Reading and writing binary files.
- Command-line argument handling (`argc` and `argv`).
- String manipulation.
- Working with ID3 metadata.
- Updating specific metadata frames.

## 🚀 Future Improvements
- Support for additional ID3 frames.
- Support for more text encodings.
- Improved error handling.

## 👨‍💻 Author

**Aitha Srinath**
