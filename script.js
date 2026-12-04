const courseData = [
 {id:1,title:"Web Development (Full Stack)",category:"Programming",level:"Beginner",icon:"💻",cover:"cover-purple",rating:"4.8",students:"12k",price:"₹1,999",teacher:"Alex Morgan",description:"Build responsive websites with HTML, CSS, JavaScript and backend tools."},
 {id:2,title:"Python Programming",category:"Programming",level:"Beginner",icon:"🐍",cover:"cover-blue",rating:"4.7",students:"10k",price:"₹1,499",teacher:"Noah Williams",description:"Learn Python fundamentals through practical coding exercises."},
 {id:3,title:"Data Science with Python",category:"Data Science",level:"Intermediate",icon:"📊",cover:"cover-green",rating:"4.8",students:"8k",price:"₹2,499",teacher:"Dr. Emily Carter",description:"Explore data analysis, visualization and predictive models."},
 {id:4,title:"Artificial Intelligence",category:"Data Science",level:"Intermediate",icon:"🤖",cover:"cover-purple",rating:"4.7",students:"9k",price:"₹2,999",teacher:"Dr. Emily Carter",description:"Understand machine learning concepts and AI applications."},
 {id:5,title:"UI/UX Design",category:"Design",level:"All levels",icon:"🎨",cover:"cover-peach",rating:"4.6",students:"7k",price:"₹1,799",teacher:"Sarah Johnson",description:"Design user-friendly interfaces, wireframes and prototypes."},
 {id:6,title:"Digital Marketing",category:"Business",level:"Beginner",icon:"📈",cover:"cover-yellow",rating:"4.7",students:"6k",price:"₹1,299",teacher:"Mia Patel",description:"Learn SEO, social media strategy and digital campaigns."}
];

let selectedCategory = "All";
const courseGrid = document.getElementById("courseGrid");
const courseSearch = document.getElementById("courseSearch");
const headerSearch = document.getElementById("headerSearch");

function renderCourses() {
  const term = courseSearch.value.trim().toLowerCase();
  const filtered = courseData.filter(course => {
    const categoryMatch = selectedCategory === "All" || course.category === selectedCategory;
    const textMatch = [course.title, course.category, course.teacher].join(" ").toLowerCase().includes(term);
    return categoryMatch && textMatch;
  });
  courseGrid.innerHTML = filtered.length ? filtered.map(course => `
    <article class="course-card">
      <div class="course-cover ${course.cover}"><span>${course.category}</span>${course.icon}</div>
      <div class="course-content">
        <div class="course-meta"><span>${course.level}</span><span>◷ Self-paced</span></div>
        <h3>${course.title}</h3><p>${course.description}</p>
        <div class="course-meta"><span>By ${course.teacher}</span><span class="rating">★ ${course.rating} (${course.students})</span></div>
        <div class="course-bottom"><span class="course-price">${course.price}<small>Full course access</small></span>
        <button class="btn enroll-btn" data-course-id="${course.id}">Enroll Now</button></div>
      </div>
    </article>`).join("") : `<div class="empty-state">No courses found. Try another search or category.</div>`;
}

document.getElementById("filters").addEventListener("click", event => {
  const button = event.target.closest("[data-category]");
  if (!button) return;
  selectedCategory = button.dataset.category;
  document.querySelectorAll(".filter").forEach(item => item.classList.toggle("active", item === button));
  renderCourses();
});

courseSearch.addEventListener("input", renderCourses);
headerSearch.addEventListener("input", () => {
  courseSearch.value = headerSearch.value;
  selectedCategory = "All";
  document.querySelectorAll(".filter").forEach(item => item.classList.toggle("active", item.dataset.category === "All"));
  renderCourses();
});
courseGrid.addEventListener("click", event => {
  const button = event.target.closest("[data-course-id]");
  if (!button) return;
  const course = courseData.find(item => item.id === Number(button.dataset.courseId));
  showToast(`You selected "${course.title}". Connect the enrollment API to complete registration.`);
});

document.querySelectorAll("[data-dialog]").forEach(button => {
  button.addEventListener("click", () => document.getElementById(button.dataset.dialog).showModal());
});
document.getElementById("menuToggle").addEventListener("click", () => document.getElementById("navLinks").classList.toggle("open"));
document.querySelectorAll("#navLinks a").forEach(link => link.addEventListener("click", () => document.getElementById("navLinks").classList.remove("open")));

function showToast(message) {
  const toast = document.getElementById("toast");
  toast.textContent = message;
  toast.classList.add("show");
  clearTimeout(window.toastTimeout);
  window.toastTimeout = setTimeout(() => toast.classList.remove("show"), 3200);
}
document.getElementById("newsletterForm").addEventListener("submit", event => {
  event.preventDefault();
  showToast("Thanks for subscribing! Connect a mailing service to save subscribers.");
  event.target.reset();
});
["loginForm", "signupForm"].forEach(id => {
  document.getElementById(id).addEventListener("submit", event => {
    event.preventDefault();
    showToast("This is a front-end demo. Connect the C++ backend and database for account access.");
    event.target.closest("dialog").close();
    event.target.reset();
  });
});

renderCourses();
