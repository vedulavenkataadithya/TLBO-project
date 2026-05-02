# TLBO Experimental Simulator (TF Study)

This project implements a simple Teaching-Learning Based Optimization (TLBO) system in C++ and uses it as a controlled experiment to study how the Teaching Factor (TF) affects optimization behavior.

## 📌 What this project does

We run three separate experiments:

- TF = 1 (pure exploitation behavior)
- TF = 2 (more exploration-driven behavior)
- TF = random (classic TLBO baseline)

Each experiment is completely independent and starts from a fresh population.

## ⚙️ Algorithm structure

The optimizer works in two main phases:

### 1. Teacher Phase
The best solution in the population acts as the teacher and shifts all learners toward itself using:

- population mean
- teaching factor (TF)

This controls how aggressively learning happens.

### 2. Learner Phase
Each learner interacts with a partner and improves if the partner has better fitness.

## 📊 What is measured

For every run, the system records:

- Best fitness over iterations (convergence)
- Number of computations performed (efficiency)

## 📈 Outputs

The program generates:

- convergence.png → comparison of convergence speed
- compute.png → computation vs optimization progress

## 🧪 Objective function

By default, the system minimizes:

f(x) = Σ x²-x

but it can be replaced with any function.

## 🔬 Purpose

This project is not just an optimizer—it is an experimental framework to study how algorithm design choices (like TF) affect convergence speed and computational efficiency.

It is useful for:
- optimization research
- metaheuristic comparison
- educational simulations
