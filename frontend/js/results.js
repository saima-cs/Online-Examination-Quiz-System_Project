// ===== My Results page logic =====

async function loadResults() {
  const message = document.getElementById("resultsMessage");
  const result = await apiRequest("/api/results");

  if (!result.ok || !result.data.success) {
    showMessage(message, result.data.message || "Could not load results.", "error");
    return;
  }

  message.textContent = "";
  const list = result.data.results;
  const body = document.getElementById("resultsBody");

  document.getElementById("resultsPanel").classList.remove("hidden");

  if (list.length === 0) {
    document.getElementById("emptyState").classList.remove("hidden");
    return;
  }

  // ----- statistics -----
  let sum = 0;
  let best = 0;
  for (let i = 0; i < list.length; i++) {
    sum += list[i].percentage;
    if (list[i].percentage > best) {
      best = list[i].percentage;
    }
  }
  document.getElementById("statAttempts").textContent = list.length;
  document.getElementById("statAverage").textContent = Math.round(sum / list.length) + "%";
  document.getElementById("statBest").textContent = best + "%";
  document.getElementById("statsGrid").classList.remove("hidden");

  // ----- table rows -----
  for (let i = 0; i < list.length; i++) {
    const r = list[i];
    const row = document.createElement("tr");

    row.appendChild(createElement("td", "", i + 1));

    const typeCell = document.createElement("td");
    typeCell.appendChild(createElement("span", "badge badge-type", r.type));
    row.appendChild(typeCell);

    row.appendChild(createElement("td", "", r.title));
    row.appendChild(createElement("td", "", r.score + " / " + r.total));
    row.appendChild(createElement("td", "", r.percentage + "%"));
    row.appendChild(createElement("td", "", r.grade));

    const statusCell = document.createElement("td");
    const badgeClass = r.status === "Pass" ? "badge badge-pass" : "badge badge-fail";
    statusCell.appendChild(createElement("span", badgeClass, r.status));
    row.appendChild(statusCell);

    // the saved date looks like "2026-12-10 14:18": show the date and the time in two columns
    const parts = String(r.date).split(" ");
    row.appendChild(createElement("td", "", parts[0]));
    row.appendChild(createElement("td", "", parts.length > 1 ? parts[1] : ""));
    body.appendChild(row);
  }
}

document.addEventListener("DOMContentLoaded", loadResults);
