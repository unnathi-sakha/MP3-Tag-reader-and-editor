# MP3 Tag Reader and Editor (ID3v2.3)

A command-line based **MP3 Tag Reader and Editor written in C** that works with the **ID3v2.3** metadata format. The application allows users to view and edit MP3 song information without affecting the actual audio data.

---

## Features

* View all MP3 metadata
* Edit specific ID3v2.3 tag fields
* Supports widely used ID3v2.3 format
* Audio data remains unchanged
* Menu-style command-line options
* Modular and maintainable code structure

---

## Supported ID3v2.3 Frames

* **TIT2** – Song Title
* **TPE1** – Artist Name
* **TALB** – Album Name
* **TYER** – Year
* **COMM** – Comments

---

## Command-Line Options

```
-v                View all metadata
-e <tag> <value>  Edit a specific tag
-h                Display help menu
```

Example:

```
./mp3tag -e TIT2 "New Song Title" song.mp3
```

---

## Technologies Used

* C Programming
* Binary File Handling
* Bitwise Operations
* String Manipulation
* ID3v2.3 Specification

---
