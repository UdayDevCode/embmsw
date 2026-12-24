**Clone a newly created GitHub repo to a local folder on Ubuntu**

### 1. Prerequisites
Make sure Git is installed:
```bash
sudo apt update
sudo apt install git
```

Check it:
```bash
git --version
```

---

### Method 1: Clone with HTTPS (easiest for beginners)

1. On GitHub, open your new repository.
2. Click the green **Code** button → choose **HTTPS**.
3. Copy the URL (looks like `https://github.com/username/repo-name.git`).

4. In your terminal, go to the folder where you want the project:
```bash
cd ~/Desktop          # or any other folder
```

5. Clone it:
```bash
git clone https://github.com/username/repo-name.git
```

6. Enter the new folder:
```bash
cd repo-name
```

**Note**: The first time you push/pull, GitHub will ask for your username + a **Personal Access Token** (not your password). You can create one in GitHub → Settings → Developer settings → Personal access tokens.

---

### Method 2: Clone with SSH (recommended for daily use)

#### Step A – Set up SSH key (only needed once)

1. Generate an SSH key (if you don’t already have one):
```bash
ssh-keygen -t ed25519 -C "your_email@example.com"
```
Press Enter to accept the default location (`~/.ssh/id_ed25519`). You can set a passphrase or leave it empty.

2. Start the ssh-agent and add the key:
```bash
eval "$(ssh-agent -s)"
ssh-add ~/.ssh/id_ed25519
```

3. Copy the public key:
```bash
cat ~/.ssh/id_ed25519.pub
```
Copy the entire output.

4. Add it to GitHub:
- GitHub → **Settings** → **SSH and GPG keys** → **New SSH key**
- Paste the key and save.

5. Test the connection:
```bash
ssh -T git@github.com
```
You should see a success message.

#### Step B – Clone the repository

1. On GitHub, open your repo → green **Code** button → choose **SSH**.
2. Copy the URL (looks like `git@github.com:username/repo-name.git`).

3. Clone it:
```bash
cd ~/Desktop          # or your preferred location
git clone git@github.com:username/repo-name.git
cd repo-name
```

---

### Quick comparison

| Method | Command example                                      | Authentication          | Best for          |
|--------|------------------------------------------------------|-------------------------|-------------------|
| HTTPS  | `git clone https://github.com/user/repo.git`         | Username + Token        | Quick / temporary |
| SSH    | `git clone git@github.com:user/repo.git`             | SSH key (once set up)   | Daily development |

---

### Extra useful commands after cloning
```bash
git status                # check current state
git remote -v             # see remote URLs
git branch                # list branches
```

Would you like me to also show how to push your first commit after cloning?
