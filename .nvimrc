" ShadeTech project settings, loaded through 'exrc' after the user config.
" Neovim asks to trust this file again whenever it changes.

" Match .clang-format: 4 spaces, never tabs.
set expandtab tabstop=4 shiftwidth=4 softtabstop=4

" `env` keeps the task runner on the default errorformat, which understands
" clang output. A command starting with `python3` gets the Python one instead.
let s:build = has('win32') ? 'python build.py' : 'env python3 build.py'

" <F5>: build and run
let g:run_command = s:build . ' --run'

" <C-b>: build only
if exists(':OverseerShell') == 2
    execute 'nnoremap <C-b> <Cmd>OverseerShell ' . s:build . '<CR>'
else
    execute 'nnoremap <C-b> :!' . s:build . '<CR>'
endif

" <S-F5>: adds a "ShadeTech (debug)" entry that launches the latest debug build
lua << EOF
local root = vim.fn.getcwd()
local has_dap, dap = pcall(require, "dap")
local has_debuggers, debuggers = pcall(require, "config.debuggers")
if not (has_dap and has_debuggers) then return end

local function newest_debug_binary()
    local name = vim.fn.has("win32") == 1 and "main.exe" or "main"
    local newest, newest_time
    for _, path in ipairs(vim.fn.glob(root .. "/build/*-Debug/" .. name, false, true)) do
        local time = vim.fn.getftime(path)
        if not newest or time > newest_time then
            newest, newest_time = path, time
        end
    end
    if not newest then
        vim.notify("No debug build found, build first with <C-b>", vim.log.levels.WARN)
        return dap.ABORT
    end
    return newest
end

dap.providers.configs["a.shadetech"] = function(buf)
    local ft = vim.bo[buf].filetype
    local adapter = (ft == "c" or ft == "cpp") and debuggers.native()
    if not adapter then return {} end
    return {
        {
            name = "ShadeTech (debug)",
            type = adapter,
            request = "launch",
            program = newest_debug_binary,
            cwd = root,
        },
    }
end
EOF
