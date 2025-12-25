# TravelEase - Graph-Based Ride Booking System 🚗

[![C](https://img.shields.io/badge/C-Programming-blue)](https://www.cprogramming.com/)
[![Data Structures](https://img.shields.io/badge/Data%20Structures-Graphs-green)](https://en.wikipedia.org/wiki/Graph_(abstract_data_type))
[![Algorithms](https://img.shields.io/badge/Algorithms-Dijkstra%2C%20QuickSort-orange)](https://en.wikipedia.org/wiki/Dijkstra%27s_algorithm)
[![License](https://img.shields.io/badge/License-MIT-yellow)](LICENSE)

A comprehensive ride-booking system implemented in C using graph data structures and various algorithms for optimal pathfinding and rider selection.

## 📋 Table of Contents
- [Features](#features)
- [Data Structures](#data-structures)
- [Algorithms](#algorithms)
- [System Architecture](#system-architecture)

## ✨ Features

### Core Features
- **Graph-Based Navigation**: Represent city locations as vertices and roads as edges
- **Dijkstra's Algorithm**: Find shortest paths between locations
- **Smart Rider Matching**: Sort available riders by ratings using QuickSort
- **User Authentication**: Secure login/registration system with password masking
- **Travel History**: Track user trips with detailed records
- **Rating System**: Rate riders with average rating calculation
- **Cost Calculation**: Dynamic pricing based on vehicle type and distance
- **Top Customers**: Identify most frequent travelers

### Advanced Features
- **Pattern Matching**: Brute-force string matching for authentication
- **File Persistence**: Store user data, ratings, and travel history
- **Interactive UI**: ASCII art and formatted displays
- **Real-time Simulation**: Ride booking with time delays

## 🏗️ Data Structures

### Graph Implementation

typedef struct graph {
    int no_vertices;
    ADJACENT_LIST *arr;
} GRAPH;



### Key Structures
- **RIDER**: Stores rider information (name, vehicle, rating)
- **NODE**: Graph vertex with adjacency list
- **USER**: Authentication credentials
- **TRAVEL_HISTORY**: Trip records with ratings

⚙️ Algorithms
1. Dijkstra's Algorithm (Pathfinding)
Finds shortest path between any two locations

Time Complexity: O(V²) with adjacency lists

Returns distance and optimal route

2. QuickSort (Rider Sorting)
Sorts available riders by ratings in descending order

Time Complexity: O(n log n) average case

Used for displaying best-rated riders first

3. Brute Force Pattern Matching (Authentication)
Compares user credentials with stored data

Used for login validation

4. BFS-like Traversal (Graph Operations)
For finding vertices and displaying adjacency lists

## 🏗️ System Architecture

The system follows a layered architecture to separate user interaction from the core graph-based logic.

```text
┌─────────────────────────────────────────────┐
│                USER INTERFACE               │
├─────────────────────────────────────────────┤
│   Authentication  │  Ride Booking  │  History│
├─────────────────────────────────────────────┤
│         GRAPH OPERATIONS (Dijkstra)         │
├─────────────────────────────────────────────┤
│         DATA STRUCTURES (Graph, Lists)      │
├─────────────────────────────────────────────┤
│       FILE PERSISTENCE (txt files)          │
└─────────────────────────────────────────────┘
