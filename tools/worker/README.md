# Build on a server

The original compilers are 32-bit Linux programs. On an x86-64 Linux server they run directly, in a container, which is much faster than on a Mac. Nothing is installed on the server itself.

1. Clone the repository on the server:

   ```bash
   git clone git@github.com:Laudenlaruto/faydark.git ~/faydark && cd ~/faydark
   ```

2. Make the container image:

   ```bash
   docker build -t faydark-worker tools/worker
   ```

3. Copy your own `SLUS_205.65` into the folder `iso`.

4. Install the tools and split the executable:

   ```bash
   tools/worker/run.sh tools/worker/setup.sh
   ```

5. Build. The last line must start with `OK`:

   ```bash
   tools/worker/run.sh .venv/bin/ninja
   ```

`tools/worker/run.sh <command>` runs a command in the container. It can use 16 processors and 6 GB of memory. To change this, set `WORKER_CPUS` and `WORKER_MEM`.
