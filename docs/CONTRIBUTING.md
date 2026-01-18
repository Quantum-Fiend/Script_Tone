# Contributing to SonicForge

Thank you for your interest in contributing to SonicForge! We welcome contributions from developers of all skill levels.

## 🤝 Code of Conduct
We are committed to providing a friendly, safe, and welcoming environment for all. Please be respectful and considerate in your interactions.

## 🚀 How to Contribute

1.  **Fork the repository**.
2.  **Create a feature branch**: `git checkout -b feature/amazing-feature`.
3.  **Commit your changes**: `git commit -m 'Add some amazing feature'`.
4.  **Push to the branch**: `git push origin feature/amazing-feature`.
5.  **Open a Pull Request**.

## 💻 Coding Standards

### C Core
*   **Standard**: C11.
*   **Style**: K&R style braces. 4 spaces indentation.
*   **Error Handling**: ALWAYS return error codes. NEVER crash or `exit()`.
*   **Real-Time Safety**: NO `malloc`, `free`, or `printf` in the audio callback path.

### Bindings
*   **Python**: Follow PEP 8.
*   **Lua**: Follow standard Lua style guides.

## 🐛 Reporting Bugs
Please use the GitHub Issue tracker to report bugs. Include your OS, compiler version, and steps to reproduce.
