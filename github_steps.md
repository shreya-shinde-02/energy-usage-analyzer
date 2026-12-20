# GitHub Steps (do these yourself so the commit history is yours)

1. Unzip the project and open a terminal in the folder.
2. Edit `<Your Name>`, roll number, division and GitHub link in `README.md`, `docs/project_proposal.md` and `LICENSE`.
3. Create an empty repository on GitHub named `energy-usage-analyzer` (no README).
4. Make several meaningful commits, for example:

```
git init
git add .gitignore LICENSE
git commit -m "Create initial project structure"
git add include/common.h include/record.h src/record.c
git commit -m "Add energy record data model and record operations"
git add include/validation.h src/validation.c
git commit -m "Implement input validation"
git add include/report.h src/report.c
git commit -m "Add cost, status and report calculations"
git add include/file_handler.h src/file_handler.c data
git commit -m "Add file-storage module and sample data"
git add include/ui.h src/ui.c src/main.c
git commit -m "Add menu interface and main control flow"
git add tests
git commit -m "Add Google Test unit tests"
git add Makefile
git commit -m "Add Makefile with all, run, test and clean targets"
git add README.md docs
git commit -m "Document build and run steps, proposal and design"
git branch -M main
git remote add origin https://github.com/<your-username>/energy-usage-analyzer.git
git push -u origin main
```

5. Verify in a fresh folder:

```
git clone https://github.com/<your-username>/energy-usage-analyzer.git
cd energy-usage-analyzer
make all && make test && make run
```
