# Student Portal

A legacy student portal codebase being incrementally improved using Git version control.

## Project Overview

The Student Portal is a software application designed to organize common student-related operations in a structured and maintainable codebase.

The project is being developed incrementally to demonstrate practical Git version-control workflows, including branching, merging, file management, history inspection, conflict resolution, and release tagging.

## Features

The portal is planned around the following core capabilities:

- Student authentication and login management
- Student profile management
- Dashboard for displaying student information
- Application and academic information management
- Configurable user settings
- Modular source organization for easier maintenance

## Project Structure

The project is organized into separate directories so that authentication, student information, dashboard functionality, and configuration can be maintained independently.

```text
student_portal/
├── src/
│   ├── auth/
│   ├── profile/
│   ├── dashboard/
│   └── settings/
├── tests/
├── README.md
└── .gitignore

## Requirements

Before running the project, ensure the following tools are available:

- Git
- A C++ compiler supporting C++17 or later
- A terminal or command-line environment
- A text editor or IDE such as Visual Studio Code

## Installation

Clone the repository and move into the project directory:

```bash
git clone <repository-url>
cd student_portal

## Execution

Compile the application using a C++17-compatible compiler:

```bash
g++ -std=c++17 src/main.cpp -o student_portal

## Project Status

Initial repository setup completed.
