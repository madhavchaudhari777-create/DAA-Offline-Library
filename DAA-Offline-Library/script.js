
const programFiles = [
    "0-1Knapsack.cpp",
    "binarySearch.cpp",
    "fractionalKnapsack.cpp",
    "GraphColoring.cpp",
    "jobScheduling.cpp",
    "maxMin.cpp",
    "Median.cpp",
    "mergeSort.cpp",
    "quickSort.cpp",
    "RabinKarp.cpp",
    "RandomizedQuickSort.cpp",
    "strassens.cpp",
    "StringMatching.cpp",
    "SumOfSubsets.cpp"
];

const programList = document.getElementById("programList");
const search = document.getElementById("search");
const welcome = document.getElementById("welcome");
const viewer = document.getElementById("viewer");
const codeTitle = document.getElementById("codeTitle");
const codeDisplay = document.getElementById("codeDisplay");
const codeInfo = document.getElementById("codeInfo");
const total = document.getElementById("total");
const copyBtn = document.getElementById("copyBtn");

let programs = [];
let selectedFile = null;

function formatName(filename) {
    return filename
        .replace(/\.cpp$/i, "")
        .replace(/([a-z])([A-Z])/g, "$1 $2")
        .replace(/_/g, " ")
        .replace(/^\d+-/, "")
        .replace(/\b\w/g, c => c.toUpperCase());
}

async function initializeLibrary() {
    programList.innerHTML =
        '<div class="empty">Loading programs...</div>';

    const results = await Promise.all(
        programFiles.map(async filename => {
            try {
                const response = await fetch(
                    "./codes/" + encodeURIComponent(filename)
                );

                if (!response.ok) {
                    throw new Error("File not found");
                }

                const code = await response.text();

                return {
                    name: filename,
                    code: code,
                    error: false
                };

            } catch (error) {
                console.error(filename, error);

                return {
                    name: filename,
                    code: "",
                    error: true
                };
            }
        })
    );

    programs = results;

    const failed = programs.filter(program => program.error);

    total.textContent =
        `${programs.length - failed.length} / ${programFiles.length} programs loaded`;

    renderPrograms(programs);

    if (programs.length > 0) {
        welcome.classList.remove("hidden");
        viewer.classList.add("hidden");
    }

    if (failed.length > 0) {
        programList.insertAdjacentHTML(
            "beforeend",
            `<div class="empty">${failed.length} file(s) could not be loaded. Check filenames in the codes folder.</div>`
        );
    }
}

function renderPrograms(items) {
    programList.innerHTML = "";

    if (items.length === 0) {
        programList.innerHTML =
            '<div class="empty">No matching programs found.</div>';
        return;
    }

    items.forEach(program => {
        const div = document.createElement("div");

        div.className = "program";
        div.textContent = "▸ " + formatName(program.name);

        if (selectedFile === program.name) {
            div.classList.add("active");
        }

        if (program.error) {
            div.title = "File could not be loaded";
        }

        div.addEventListener("click", () => {
            loadProgram(program);
        });

        programList.appendChild(div);
    });
}

function loadProgram(program) {
    if (program.error) {
        alert("Could not load " + program.name +
              ". Please check the file in your codes folder.");
        return;
    }

    selectedFile = program.name;

    codeTitle.textContent = formatName(program.name);

    codeInfo.textContent =
        program.name + " | " +
        program.code.split("\n").length + " lines";

    codeDisplay.textContent = program.code;

    welcome.classList.add("hidden");
    viewer.classList.remove("hidden");

    renderPrograms(
        programs.filter(item =>
            item.name.toLowerCase().includes(search.value.toLowerCase())
        )
    );
}

search.addEventListener("input", function () {
    const query = this.value.toLowerCase();

    const filtered = programs.filter(program =>
        program.name.toLowerCase().includes(query)
    );

    renderPrograms(filtered);
});

copyBtn.addEventListener("click", async () => {
    const code = codeDisplay.textContent;

    if (!code) return;

    try {
        await navigator.clipboard.writeText(code);
    } catch (error) {
        const textarea = document.createElement("textarea");
        textarea.value = code;
        document.body.appendChild(textarea);
        textarea.select();
        document.execCommand("copy");
        textarea.remove();
    }

    copyBtn.textContent = "Copied!";

    setTimeout(() => {
        copyBtn.textContent = "Copy Code";
    }, 1500);
});

initializeLibrary();
