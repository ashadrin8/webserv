// (() => {
//     "use strict";

//     const $ = (id) => document.getElementById(id);

//     const choiceForm = $("form");
//     const choiceInput = $("choice");
//     const result = $("result");
//     const visitNumber = $("visit-number");
//     const lastLine = $("last-line");
//     const lastChoice = $("last-choice");
//     const greeting = $("greeting");

//     const uploadForm = $("upload-form");
//     const imageInput = $("image-file");
//     const fileLabel = $("file-label");
//     const previewWrap = $("image-preview-wrap");
//     const preview = $("image-preview");
//     const imageStatus = $("image-status");
//     const deleteButton = $("delete-button");
//     const imageGallery = $("image-gallery");
//     const imageCount = $("image-count");

//     const wordForm = $("word-form");
//     const wordInput = $("word-input");
//     const postWordButton = $("post-word");
//     const archiveStatus = $("archive-status");
//     const wordList = $("word-list");
//     const wordCount = $("word-count");

//     const terminal = $("terminal-log");
//     const UPLOAD_URL = "/uploads/";

//     // let visitCount = Number(localStorage.getItem("choiceMachineVisits") || 0) + 1;
//     // localStorage.setItem("choiceMachineVisits", String(visitCount));
//     // visitNumber.textContent = String(visitCount).padStart(4, "0");
//     // greeting.textContent = `WELCOME, VISITOR_${String(visitCount).padStart(3, "0")}`;

//     let previousChoice = localStorage.getItem("choiceMachineLastChoice");
//     if (previousChoice) {
//         lastChoice.textContent = previousChoice;
//         lastLine.hidden = false;
//         $("first-visit").hidden = true;
//     }

//     let lastUploadedUrl = sessionStorage.getItem("choiceMachineLastUpload") || "";
//     let previewObjectUrl = "";

//     function addTerminalLine(message) {
//         const line = document.createElement("p");
//         line.textContent = `> ${message}`;
//         const cursor = terminal.querySelector(".terminal-cursor");
//         if (cursor) cursor.remove();
//         terminal.appendChild(line);

//         const newCursor = document.createElement("p");
//         newCursor.className = "terminal-cursor";
//         newCursor.textContent = "> _";
//         terminal.appendChild(newCursor);

//         while (terminal.children.length > 9) terminal.removeChild(terminal.firstElementChild);
//     }

//     function showResult(message) {
//         result.textContent = message;
//     }

//     // A tiny two-note 8-bit confirmation sound, generated locally.
//     function playUploadSound() {
//         const AudioContextClass = window.AudioContext || window.webkitAudioContext;
//         if (!AudioContextClass) return;
//         try {
//             const context = new AudioContextClass();
//             context.resume().catch(() => {});
//             const now = context.currentTime;
//             [740, 1110].forEach((frequency, index) => {
//                 const start = now + index * 0.085;
//                 const duration = index === 0 ? 0.075 : 0.11;
//                 const oscillator = context.createOscillator();
//                 const gain = context.createGain();
//                 oscillator.type = "square";
//                 oscillator.frequency.setValueAtTime(frequency, start);
//                 gain.gain.setValueAtTime(0.0001, start);
//                 gain.gain.exponentialRampToValueAtTime(0.05, start + 0.012);
//                 gain.gain.exponentialRampToValueAtTime(0.0001, start + duration);
//                 oscillator.connect(gain);
//                 gain.connect(context.destination);
//                 oscillator.start(start);
//                 oscillator.stop(start + duration + 0.01);
//             });
//             window.setTimeout(() => context.close().catch(() => {}), 500);
//         } catch (_) {
//             // Sound is optional; upload itself should still work.
//         }
//     }

//     // choiceForm.addEventListener("submit", (event) => {
//     //     event.preventDefault();
//     //     const value = choiceInput.value.trim();
//     //     if (!value) {
//     //         showResult("you have to choose something, unfortunately.");
//     //         choiceInput.focus();
//     //         return;
//     //     }

//     //     const options = [
//     //         `the machine has accepted "${value}". questionable.`,
//     //         `"${value}"? an interesting and possibly regrettable choice.`,
//     //         `excellent. or not. the machine remains neutral.`,
//     //         `"${value}" has been added to the general situation.`
//     //     ];
//     //     showResult(options[Math.floor(Math.random() * options.length)]);

//     //     if (previousChoice) {
//     //         lastChoice.textContent = previousChoice;
//     //         lastLine.hidden = false;
//     //         $("first-visit").hidden = true;
//     //     }
//     //     localStorage.setItem("choiceMachineLastChoice", value);
//     //     previousChoice = value;
//     //     choiceInput.value = "";
//     // });

//     const choices = new Map([
//         ["alligator", "/images/alligator.jpg"],
//         ["strawberry", "/images/strawberry.jpg"],
//         ["disappointment", "/images/disappointment.jpg"],
//         ["jason funderberker", "/images/jason.jpg"]
//     ]);

//     choiceForm.addEventListener("submit", (event) => {
//         event.preventDefault();

//         const value = choiceInput.value.trim();

//         if (!value) {
//             showResult("you have to choose something.");
//             return;
//         }

//         const normalized = value.toLowerCase()
//             .replace(/^(a|an|the)\s+/, "");

//         if (choices.has(normalized)) {
//             // showResult(`one ${normalized}. as requested.`);
//             showResult();

//             const img = document.createElement("img");

//             img.src = choices.get(normalized);
//             img.alt = normalized;
//             img.className = "choice-image";

//             result.appendChild(img);
//         }
//         else {
//             showResult(`no ${value}.`);
//         }

//         if (previousChoice) {
//             lastChoice.textContent = previousChoice;
//             lastLine.hidden = false;
//             $("first-visit").hidden = true;
//         }

//         localStorage.setItem("choiceMachineLastChoice", value);
//         previousChoice = value;

//         choiceInput.value = "";
//     });

//     // function parseUploadLinks(listingHtml, extensions) {
//     //     const parsed = new DOMParser().parseFromString(listingHtml, "text/html");
//     //     return Array.from(parsed.querySelectorAll("a[href]"))
//     //         .map((anchor) => new URL(anchor.getAttribute("href"), UPLOAD_URL))
//     //         .filter((url) =>
//     //             url.origin === window.location.origin &&
//     //             url.pathname.startsWith(UPLOAD_URL) &&
//     //             !url.pathname.endsWith("/") &&
//     //             extensions.some((extension) => url.pathname.toLowerCase().endsWith(extension))
//     //         )
//     //         .filter((url, index, all) =>
//     //             all.findIndex((other) => other.pathname === url.pathname) === index
//     //         );
//     // }
// function parseUploadLinks(listingHtml, extensions) {
//     const parsed = new DOMParser().parseFromString(
//         listingHtml, "text/html"
//     );

//     const baseUrl = new URL(UPLOAD_URL, window.location.origin);

//     return Array.from(parsed.querySelectorAll("a[href]"))
//         .map((anchor) =>
//             new URL(anchor.getAttribute("href"), baseUrl)
//         )
//         .filter((url) =>
//             url.origin === window.location.origin &&
//             url.pathname.startsWith(UPLOAD_URL) &&
//             !url.pathname.endsWith("/") &&
//             extensions.some((extension) =>
//                 url.pathname.toLowerCase().endsWith(extension)
//             )
//         )
//         .filter((url, index, all) =>
//             all.findIndex((other) =>
//                 other.pathname === url.pathname
//             ) === index
//         );
// }
//     function updateCounts() {
//         imageCount.textContent = String(imageGallery.querySelectorAll(".image-card").length).padStart(2, "0");
//         wordCount.textContent = String(wordList.querySelectorAll(".word-card").length).padStart(2, "0");
//     }

//     function emptyState(container, message) {
//         container.replaceChildren();
//         const p = document.createElement("p");
//         p.className = "empty-archive";
//         p.textContent = message;
//         container.appendChild(p);
//     }

//     async function deleteFile(url, card, kind) {
//         const response = await fetch(url.pathname, { method: "DELETE" });
//         addTerminalLine(`DELETE ${url.pathname} ... ${response.status} ${response.statusText}`);
//         if (response.ok || response.status === 204) {
//             card.remove();
//             updateCounts();
//             if (kind === "image" && lastUploadedUrl === url.pathname) {
//                 lastUploadedUrl = "";
//                 sessionStorage.removeItem("choiceMachineLastUpload");
//                 previewWrap.hidden = true;
//                 preview.removeAttribute("src");
//             }
//             if (kind === "image" && !imageGallery.querySelector(".image-card")) {
//                 emptyState(imageGallery, "no images on file.");
//             }
//             if (kind === "word" && !wordList.querySelector(".word-card")) {
//                 emptyState(wordList, "...");
//             }
//             archiveStatus.textContent = kind === "word" ? "entry deleted." : archiveStatus.textContent;
//             showResult("gone");
//             return true;
//         }
//         throw new Error(`HTTP ${response.status}`);
//     }

//     function createDeleteButton(url, card, kind) {
//         const button = document.createElement("button");
//         button.className = "delete-word";
//         button.type = "button";
//         button.textContent = "DELETE";
//         button.addEventListener("click", async () => {
//             button.disabled = true;
//             try {
//                 await deleteFile(url, card, kind);
//             } catch (error) {
//                 button.disabled = false;
//                 if (kind === "word") archiveStatus.textContent = `could not delete: ${error.message}`;
//                 else imageStatus.textContent = `delete failed: ${error.message}`;
//             }
//         });
//         return button;
//     }

//     function renderImage(url) {
//         const card = document.createElement("article");
//         card.className = "image-card";

//         const img = document.createElement("img");
//         img.src = url.pathname;
//         img.alt = `Uploaded image ${url.pathname.split("/").pop()}`;
//         img.loading = "lazy";

//         const meta = document.createElement("div");
//         meta.className = "word-meta";
//         const filename = document.createElement("span");
//         filename.className = "word-filename";
//         filename.textContent = url.pathname.split("/").pop();
//         meta.append(filename, createDeleteButton(url, card, "image"));
//         card.append(img, meta);
//         imageGallery.appendChild(card);
//     }

//     function renderWord(text, url) {
//         const card = document.createElement("article");
//         card.className = "word-card";

//         const content = document.createElement("p");
//         content.className = "word-content";
//         content.textContent = text || "[an empty contribution]";

//         const meta = document.createElement("div");
//         meta.className = "word-meta";
//         const filename = document.createElement("span");
//         filename.className = "word-filename";
//         filename.textContent = url.pathname.split("/").pop();
//         meta.append(filename, createDeleteButton(url, card, "word"));
//         card.append(content, meta);
//         wordList.appendChild(card);
//     }

//     async function loadSession() {
//         try {
//             const response = await fetch("/cookies/cookie.py", {
//                 method: "GET",
//                 credentials: "same-origin",
//                 cache: "no-store"
//             });

//             if (!response.ok)
//                 throw new Error(`HTTP ${response.status}`);

//             const data = await response.json();

//             greeting.textContent = data.greeting;

//             visitNumber.textContent = String(data.visits).padStart(4, "0");

//             console.log("Session data:", data);

//         } catch (error) {
//             console.error("Could not load session:", error);
//         }
//     }

//     async function loadArchive() {
//         try {
//             const response = await fetch(UPLOAD_URL, { method: "GET", cache: "no-store" });
//             addTerminalLine(`GET ${UPLOAD_URL} ... ${response.status} ${response.statusText}`);
//             if (!response.ok) throw new Error(`HTTP ${response.status}`);

//             const listing = await response.text();
//             const imageUrls = parseUploadLinks(listing, [".png", ".jpg", ".jpeg", ".gif", ".webp", ".bmp", ".svg", ".avif"]);
//             const wordUrls = parseUploadLinks(listing, [".txt"]);

//             imageGallery.replaceChildren();
//             wordList.replaceChildren();

//             // The <img> elements below perform ordinary GET requests themselves.
//             // Avoid HEAD because this Webserv may not implement that method.
//             const imageResults = imageUrls;

//             const wordResults = await Promise.all(wordUrls.map(async (url) => {
//                 try {
//                     const fileResponse = await fetch(url.pathname, { method: "GET", cache: "no-store" });
//                     if (!fileResponse.ok) return null;
//                     return { url, text: await fileResponse.text() };
//                 } catch (_) { return null; }
//             }));

//             const validImages = imageResults.reverse();
//             const validWords = wordResults.filter(Boolean).reverse();

//             if (validImages.length) validImages.forEach(renderImage);
//             else emptyState(imageGallery, "no images on file.");

//             if (validWords.length) validWords.forEach((entry) => renderWord(entry.text, entry.url));
//             else emptyState(wordList, "...");

//             updateCounts();
//             archiveStatus.textContent = `${validWords.length} words archived.`;
//         } catch (error) {
//             emptyState(imageGallery, "could not read the image cabinet.");
//             emptyState(wordList, "the word archive is unavailable.");
//             archiveStatus.textContent = `archive unavailable (${error.message}); check GET + autoindex on /uploads/.`;
//             updateCounts();
//         }
//     }

//     imageInput.addEventListener("change", () => {
//         const file = imageInput.files && imageInput.files[0];
//         fileLabel.textContent = file ? file.name : "choose an image...";
//         if (file && file.type.startsWith("image/")) {
//             if (previewObjectUrl) URL.revokeObjectURL(previewObjectUrl);
//             previewObjectUrl = URL.createObjectURL(file);
//             preview.src = previewObjectUrl;
//             previewWrap.hidden = false;
//             imageStatus.textContent = "ready to send";
//         }
//     });

//     uploadForm.addEventListener("submit", async (event) => {
//         event.preventDefault();
//         const file = imageInput.files && imageInput.files[0];

//         if (!file || !file.type.startsWith("image/")) {
//             showResult("choose an image first.");
//             return;
//         }

//         const submitButton = uploadForm.querySelector('button[type="submit"]');
//         submitButton.disabled = true;
//         submitButton.textContent = "UPLOADING...";

//         try {
//             // Raw image bytes; handlePost() writes request.body directly.
//             const response = await fetch(UPLOAD_URL, {
//                 method: "POST",
//                 headers: { "Content-Type": file.type || "application/octet-stream" },
//                 body: file
//             });
//             addTerminalLine(`POST ${UPLOAD_URL} ... ${response.status} ${response.statusText}`);

//             if (!response.ok) {
//                 imageStatus.textContent = `upload failed: HTTP ${response.status}`;
//                 showResult("you managed to miss the slot");
//                 return;
//             }

//             playUploadSound();
//             const location = response.headers.get("Location");
//             if (location) {
//                 lastUploadedUrl = new URL(location, window.location.origin).pathname;
//                 sessionStorage.setItem("choiceMachineLastUpload", lastUploadedUrl);
//                 imageStatus.textContent = `uploaded: ${file.name}`;
//                 showResult("thanks for the image");
//             } else {
//                 imageStatus.textContent = "POST succeeded; server did not return Location.";
//                 showResult("image uploaded, but its server path is unknown");
//             }

//             imageInput.value = "";
//             fileLabel.textContent = "choose another image...";
//             await loadArchive();
//         } catch (_) {
//             addTerminalLine("POST failed: network error");
//             imageStatus.textContent = "could not reach the server";
//             showResult("couldn't reach the machine");
//         } finally {
//             submitButton.disabled = false;
//             submitButton.textContent = "+ POST IMAGE";
//         }
//     });

//     deleteButton.addEventListener("click", async () => {
//         if (!lastUploadedUrl) {
//             showResult("nothing to delete. upload an image first.");
//             return;
//         }
//         try {
//             const response = await fetch(lastUploadedUrl, { method: "DELETE" });
//             addTerminalLine(`DELETE ${lastUploadedUrl} ... ${response.status} ${response.statusText}`);
//             if (response.ok || response.status === 204) {
//                 sessionStorage.removeItem("choiceMachineLastUpload");
//                 lastUploadedUrl = "";
//                 previewWrap.hidden = true;
//                 preview.removeAttribute("src");
//                 imageStatus.textContent = "";
//                 showResult("gone");
//                 await loadArchive();
//             } else showResult(`deletion failed. HTTP ${response.status}.`);
//         } catch (_) {
//             addTerminalLine("DELETE failed: network error");
//             showResult("failed to delete");
//         }
//     });

//     wordForm.addEventListener("submit", async (event) => {
//         event.preventDefault();
//         const value = wordInput.value.trim();
//         if (!value) {
//             archiveStatus.textContent = "the machine requires at least one word.";
//             wordInput.focus();
//             return;
//         }

//         postWordButton.disabled = true;
//         postWordButton.textContent = "SENDING...";
//         try {
//             const response = await fetch(UPLOAD_URL, {
//                 method: "POST",
//                 headers: { "Content-Type": "text/plain; charset=utf-8" },
//                 body: value
//             });
//             addTerminalLine(`POST ${UPLOAD_URL} ... ${response.status} ${response.statusText}`);

//             if (!response.ok) {
//                 archiveStatus.textContent = `upload failed: HTTP ${response.status}`;
//                 showResult("the word was rejected by the machine.");
//                 return;
//             }

//             playUploadSound();
//             wordInput.value = "";
//             archiveStatus.textContent = "word received. filing it away...";
//             showResult("welcome word");
//             await loadArchive();
//         } catch (_) {
//             addTerminalLine("POST failed: network error");
//             archiveStatus.textContent = "could not reach the server.";
//         } finally {
//             postWordButton.disabled = false;
//             postWordButton.textContent = "+ POST WORD";
//         }
//     });

//     // Both archives are loaded from files persisted by Webserv.
//     loadSession();
//     loadArchive();

// })();


(() => {
    "use strict";

    const $ = (id) => document.getElementById(id);

    const choiceForm = $("form");
    const choiceInput = $("choice");
    const result = $("result");
    const visitNumber = $("visit-number");
    const lastLine = $("last-line");
    const lastChoice = $("last-choice");
    const greeting = $("greeting");

    const uploadForm = $("upload-form");
    const imageInput = $("image-file");
    const fileLabel = $("file-label");
    const previewWrap = $("image-preview-wrap");
    const preview = $("image-preview");
    const imageStatus = $("image-status");
    const deleteButton = $("delete-button");
    const imageGallery = $("image-gallery");
    const imageCount = $("image-count");

    const wordForm = $("word-form");
    const wordInput = $("word-input");
    const postWordButton = $("post-word");
    const archiveStatus = $("archive-status");
    const wordList = $("word-list");
    const wordCount = $("word-count");

    const terminal = $("terminal-log");
    const UPLOAD_URL = "/uploads/";

    let previousChoice = localStorage.getItem("choiceMachineLastChoice");

    if (previousChoice) {
        lastChoice.textContent = previousChoice;
        lastLine.hidden = false;
        $("first-visit").hidden = true;
    }

    let lastUploadedUrl = sessionStorage.getItem("choiceMachineLastUpload") || "";
    let previewObjectUrl = "";

    // ==================================================
    // HTTP TERMINAL
    // ==================================================

    function addTerminalLine(message) {
        const line = document.createElement("p");
        line.textContent = `> ${message}`;

        const cursor = terminal.querySelector(".terminal-cursor");

        if (cursor)
            cursor.remove();

        terminal.appendChild(line);

        const newCursor = document.createElement("p");
        newCursor.className = "terminal-cursor";
        newCursor.textContent = "> _";

        terminal.appendChild(newCursor);

        // Automatically scroll to the latest request.
        terminal.scrollTop = terminal.scrollHeight;
    }

    function terminalPath(input) {
        const url = new URL(input, window.location.href);

        return url.origin === window.location.origin
            ? url.pathname + url.search
            : url.href;
    }

    // Log all requests explicitly made through JavaScript.
    async function loggedFetch(url, options = {}) {
        const method = (options.method || "GET").toUpperCase();
        const path = terminalPath(url);

        try {
            const response = await fetch(url, options);

            const status = response.statusText
                ? `${response.status} ${response.statusText}`
                : String(response.status);

            addTerminalLine(`${method} ${path} ... ${status}`);

            return response;

        } catch (error) {
            addTerminalLine(`${method} ${path} ... REQUEST FAILED`);
            throw error;
        }
    }

    // Automatically log browser resource loads:
    // HTML, CSS, JS, images, fonts, etc.
    function startHttpTerminal() {
        const cursor = document.createElement("p");

        cursor.className = "terminal-cursor";
        cursor.textContent = "> _";

        // Remove the hardcoded terminal messages from HTML.
        terminal.replaceChildren(cursor);

        function logResource(entry) {
            // Fetch requests are already logged by loggedFetch().
            // Skip them to avoid duplicate terminal entries.
            if (entry.initiatorType === "fetch")
                return;

            const url = new URL(entry.name);

            // Ignore local blob URLs and other non-HTTP resources.
            if (url.protocol !== "http:" && url.protocol !== "https:")
                return;

            const status = entry.responseStatus || "status unavailable";

            addTerminalLine(
                `GET ${terminalPath(url.href)} ... ${status}`
            );
        }

        if (typeof PerformanceObserver === "undefined") {
            addTerminalLine("automatic resource logging unavailable");
            return;
        }

        const observer = new PerformanceObserver((list) => {
            for (const entry of list.getEntries())
                logResource(entry);
        });

        try {
            // Log the original HTML request.
            observer.observe({
                type: "navigation",
                buffered: true
            });

            // Log previously loaded and newly loaded resources.
            observer.observe({
                type: "resource",
                buffered: true
            });

        } catch (error) {
            addTerminalLine("automatic resource logging unavailable");
            console.warn("HTTP terminal observer:", error);
        }
    }

    // ==================================================
    // GENERAL HELPERS
    // ==================================================

    function showResult(message) {
        result.textContent = message;
    }

    // A tiny two-note 8-bit confirmation sound.
    function playUploadSound() {
        const AudioContextClass =
            window.AudioContext || window.webkitAudioContext;

        if (!AudioContextClass)
            return;

        try {
            const context = new AudioContextClass();

            context.resume().catch(() => {});

            const now = context.currentTime;

            [740, 1110].forEach((frequency, index) => {
                const start = now + index * 0.085;
                const duration = index === 0 ? 0.075 : 0.11;

                const oscillator = context.createOscillator();
                const gain = context.createGain();

                oscillator.type = "square";
                oscillator.frequency.setValueAtTime(frequency, start);

                gain.gain.setValueAtTime(0.0001, start);
                gain.gain.exponentialRampToValueAtTime(
                    0.05, start + 0.012
                );
                gain.gain.exponentialRampToValueAtTime(
                    0.0001, start + duration
                );

                oscillator.connect(gain);
                gain.connect(context.destination);

                oscillator.start(start);
                oscillator.stop(start + duration + 0.01);
            });

            window.setTimeout(
                () => context.close().catch(() => {}),
                500
            );

        } catch (_) {
            // Sound is optional; upload itself should still work.
        }
    }

    // ==================================================
    // CHOICE MACHINE
    // ==================================================

    const choices = new Map([
        ["alligator", "/images/alligator.jpg"],
        ["strawberry", "/images/strawberry.jpg"],
        ["disappointment", "/images/disappointment.jpg"],
        ["jason funderberker", "/images/jason.jpg"]
    ]);

    choiceForm.addEventListener("submit", (event) => {
        event.preventDefault();

        const value = choiceInput.value.trim();

        if (!value) {
            showResult("you have to choose something.");
            return;
        }

        const normalized = value.toLowerCase()
            .replace(/^(a|an|the)\s+/, "");

        if (choices.has(normalized)) {
            showResult("");

            const img = document.createElement("img");

            img.src = choices.get(normalized);
            img.alt = normalized;
            img.className = "choice-image";

            result.appendChild(img);
        }
        else {
            showResult(`no ${value}.`);
        }

        if (previousChoice) {
            lastChoice.textContent = previousChoice;
            lastLine.hidden = false;
            $("first-visit").hidden = true;
        }

        localStorage.setItem("choiceMachineLastChoice", value);

        previousChoice = value;
        choiceInput.value = "";
    });

    // ==================================================
    // DIRECTORY LISTING PARSER
    // ==================================================

    function parseUploadLinks(listingHtml, extensions) {
        const parsed = new DOMParser().parseFromString(
            listingHtml,
            "text/html"
        );

        const baseUrl = new URL(
            UPLOAD_URL,
            window.location.origin
        );

        return Array.from(parsed.querySelectorAll("a[href]"))
            .map((anchor) =>
                new URL(anchor.getAttribute("href"), baseUrl)
            )
            .filter((url) =>
                url.origin === window.location.origin &&
                url.pathname.startsWith(UPLOAD_URL) &&
                !url.pathname.endsWith("/") &&
                extensions.some((extension) =>
                    url.pathname.toLowerCase().endsWith(extension)
                )
            )
            .filter((url, index, all) =>
                all.findIndex((other) =>
                    other.pathname === url.pathname
                ) === index
            );
    }

    // ==================================================
    // ARCHIVE HELPERS
    // ==================================================

    function updateCounts() {
        imageCount.textContent = String(
            imageGallery.querySelectorAll(".image-card").length
        ).padStart(2, "0");

        wordCount.textContent = String(
            wordList.querySelectorAll(".word-card").length
        ).padStart(2, "0");
    }

    function emptyState(container, message) {
        container.replaceChildren();

        const p = document.createElement("p");

        p.className = "empty-archive";
        p.textContent = message;

        container.appendChild(p);
    }

    // ==================================================
    // DELETE FILE
    // ==================================================

    async function deleteFile(url, card, kind) {
        const response = await loggedFetch(url.pathname, {
            method: "DELETE"
        });

        if (response.ok || response.status === 204) {
            card.remove();
            updateCounts();

            if (kind === "image" && lastUploadedUrl === url.pathname) {
                lastUploadedUrl = "";

                sessionStorage.removeItem("choiceMachineLastUpload");

                previewWrap.hidden = true;
                preview.removeAttribute("src");
            }

            if (
                kind === "image" &&
                !imageGallery.querySelector(".image-card")
            ) {
                emptyState(imageGallery, "no images on file.");
            }

            if (
                kind === "word" &&
                !wordList.querySelector(".word-card")
            ) {
                emptyState(wordList, "...");
            }

            archiveStatus.textContent = kind === "word"
                ? "entry deleted."
                : archiveStatus.textContent;

            showResult("gone");

            return true;
        }

        throw new Error(`HTTP ${response.status}`);
    }

    function createDeleteButton(url, card, kind) {
        const button = document.createElement("button");

        button.className = "delete-word";
        button.type = "button";
        button.textContent = "DELETE";

        button.addEventListener("click", async () => {
            button.disabled = true;

            try {
                await deleteFile(url, card, kind);

            } catch (error) {
                button.disabled = false;

                if (kind === "word")
                    archiveStatus.textContent =
                        `could not delete: ${error.message}`;
                else
                    imageStatus.textContent =
                        `delete failed: ${error.message}`;
            }
        });

        return button;
    }

    // ==================================================
    // RENDER IMAGE
    // ==================================================

    function renderImage(url) {
        const card = document.createElement("article");
        card.className = "image-card";

        const img = document.createElement("img");

        img.src = url.pathname;
        img.alt = `Uploaded image ${url.pathname.split("/").pop()}`;
        img.loading = "lazy";

        const meta = document.createElement("div");
        meta.className = "word-meta";

        const filename = document.createElement("span");
        filename.className = "word-filename";
        filename.textContent = url.pathname.split("/").pop();

        meta.append(
            filename,
            createDeleteButton(url, card, "image")
        );

        card.append(img, meta);

        imageGallery.appendChild(card);
    }

    // ==================================================
    // RENDER WORD
    // ==================================================

    function renderWord(text, url) {
        const card = document.createElement("article");
        card.className = "word-card";

        const content = document.createElement("p");

        content.className = "word-content";
        content.textContent = text || "[an empty contribution]";

        const meta = document.createElement("div");
        meta.className = "word-meta";

        const filename = document.createElement("span");

        filename.className = "word-filename";
        filename.textContent = url.pathname.split("/").pop();

        meta.append(
            filename,
            createDeleteButton(url, card, "word")
        );

        card.append(content, meta);

        wordList.appendChild(card);
    }

    // ==================================================
    // CGI SESSION AND COOKIES
    // ==================================================

    async function loadSession() {
        try {
            const response = await loggedFetch("/cookies/cookie.py", {
                method: "GET",
                credentials: "same-origin",
                cache: "no-store"
            });

            if (!response.ok)
                throw new Error(`HTTP ${response.status}`);

            const data = await response.json();

            greeting.textContent = data.greeting;

            visitNumber.textContent = String(data.visits).padStart(4, "0");

            console.log("Session data:", data);

        } catch (error) {
            console.error("Could not load session:", error);
        }
    }

    // ==================================================
    // LOAD IMAGE AND WORD ARCHIVES
    // ==================================================

    async function loadArchive() {
        try {
            const response = await loggedFetch(UPLOAD_URL, {
                method: "GET",
                cache: "no-store"
            });

            if (!response.ok)
                throw new Error(`HTTP ${response.status}`);

            const listing = await response.text();

            const imageUrls = parseUploadLinks(listing, [
                ".png",
                ".jpg",
                ".jpeg",
                ".gif",
                ".webp",
                ".bmp",
                ".svg",
                ".avif"
            ]);

            const wordUrls = parseUploadLinks(listing, [
                ".txt"
            ]);

            imageGallery.replaceChildren();
            wordList.replaceChildren();

            // Images will perform ordinary GET requests themselves.
            const imageResults = imageUrls;

            const wordResults = await Promise.all(
                wordUrls.map(async (url) => {
                    try {
                        const fileResponse = await loggedFetch(
                            url.pathname,
                            {
                                method: "GET",
                                cache: "no-store"
                            }
                        );

                        if (!fileResponse.ok)
                            return null;

                        return {
                            url,
                            text: await fileResponse.text()
                        };

                    } catch (_) {
                        return null;
                    }
                })
            );

            const validImages = imageResults.reverse();

            const validWords = wordResults
                .filter(Boolean)
                .reverse();

            if (validImages.length)
                validImages.forEach(renderImage);
            else
                emptyState(imageGallery, "no images on file.");

            if (validWords.length)
                validWords.forEach((entry) =>
                    renderWord(entry.text, entry.url)
                );
            else
                emptyState(wordList, "...");

            updateCounts();

            archiveStatus.textContent =
                `${validWords.length} words archived.`;

        } catch (error) {
            emptyState(
                imageGallery,
                "could not read the image cabinet."
            );

            emptyState(
                wordList,
                "the word archive is unavailable."
            );

            archiveStatus.textContent =
                `archive unavailable (${error.message}); check GET + autoindex on /uploads/.`;

            updateCounts();
        }
    }

    // ==================================================
    // LOCAL IMAGE PREVIEW
    // ==================================================

    imageInput.addEventListener("change", () => {
        const file = imageInput.files && imageInput.files[0];

        fileLabel.textContent = file
            ? file.name
            : "choose an image...";

        if (file && file.type.startsWith("image/")) {
            if (previewObjectUrl)
                URL.revokeObjectURL(previewObjectUrl);

            previewObjectUrl = URL.createObjectURL(file);

            preview.src = previewObjectUrl;
            previewWrap.hidden = false;

            imageStatus.textContent = "ready to send";
        }
    });

    // ==================================================
    // POST IMAGE
    // ==================================================

    uploadForm.addEventListener("submit", async (event) => {
        event.preventDefault();

        const file = imageInput.files && imageInput.files[0];

        if (!file || !file.type.startsWith("image/")) {
            showResult("choose an image first.");
            return;
        }

        const submitButton = uploadForm.querySelector(
            'button[type="submit"]'
        );

        submitButton.disabled = true;
        submitButton.textContent = "UPLOADING...";

        try {
            // Send raw image bytes to Webserv.
            const response = await loggedFetch(UPLOAD_URL, {
                method: "POST",
                headers: {
                    "Content-Type":
                        file.type || "application/octet-stream"
                },
                body: file
            });

            if (!response.ok) {
                imageStatus.textContent =
                    `upload failed: HTTP ${response.status}`;

                showResult("you managed to miss the slot");

                return;
            }

            playUploadSound();

            const location = response.headers.get("Location");

            if (location) {
                lastUploadedUrl = new URL(
                    location,
                    window.location.origin
                ).pathname;

                sessionStorage.setItem(
                    "choiceMachineLastUpload",
                    lastUploadedUrl
                );

                imageStatus.textContent = `uploaded: ${file.name}`;

                showResult("thanks for the image");
            }
            else {
                imageStatus.textContent =
                    "POST succeeded; server did not return Location.";

                showResult(
                    "image uploaded, but its server path is unknown"
                );
            }

            imageInput.value = "";
            fileLabel.textContent = "choose another image...";

            await loadArchive();

        } catch (_) {
            imageStatus.textContent = "could not reach the server";

            showResult("couldn't reach the machine");

        } finally {
            submitButton.disabled = false;
            submitButton.textContent = "+ POST IMAGE";
        }
    });

    // ==================================================
    // DELETE LAST IMAGE
    // ==================================================

    deleteButton.addEventListener("click", async () => {
        if (!lastUploadedUrl) {
            showResult("nothing to delete. upload an image first.");
            return;
        }

        try {
            const response = await loggedFetch(lastUploadedUrl, {
                method: "DELETE"
            });

            if (response.ok || response.status === 204) {
                sessionStorage.removeItem("choiceMachineLastUpload");

                lastUploadedUrl = "";

                previewWrap.hidden = true;
                preview.removeAttribute("src");

                imageStatus.textContent = "";

                showResult("gone");

                await loadArchive();
            }
            else {
                showResult(
                    `deletion failed. HTTP ${response.status}.`
                );
            }

        } catch (_) {
            showResult("failed to delete");
        }
    });

    // ==================================================
    // POST WORD
    // ==================================================

    wordForm.addEventListener("submit", async (event) => {
        event.preventDefault();

        const value = wordInput.value.trim();

        if (!value) {
            archiveStatus.textContent =
                "the machine requires at least one word.";

            wordInput.focus();

            return;
        }

        postWordButton.disabled = true;
        postWordButton.textContent = "SENDING...";

        try {
            const response = await loggedFetch(UPLOAD_URL, {
                method: "POST",
                headers: {
                    "Content-Type": "text/plain; charset=utf-8"
                },
                body: value
            });

            if (!response.ok) {
                archiveStatus.textContent =
                    `upload failed: HTTP ${response.status}`;

                showResult("the word was rejected by the machine.");

                return;
            }

            playUploadSound();

            wordInput.value = "";

            archiveStatus.textContent =
                "word received. filing it away...";

            showResult("welcome word");

            await loadArchive();

        } catch (_) {
            archiveStatus.textContent =
                "could not reach the server.";

        } finally {
            postWordButton.disabled = false;
            postWordButton.textContent = "+ POST WORD";
        }
    });

    // ==================================================
    // INITIALIZATION
    // ==================================================

    startHttpTerminal();
    loadSession();
    loadArchive();

})();